/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <time.h>
#include <stdlib.h>
#include <sys/time.h>
#include <string.h>

#include "esp_event.h"
#include "esp_log.h"
#include "esp_lv_adapter.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "lvgl.h"
#include "nvs_flash.h"
#include "waveshare_rgb_lcd_port.h"
#include "wifi_config.h"
#include "display_config.h"
#include "driver/uart.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "esp_sntp.h"
#include "esp_crc.h"

#include "ui.h"   /* generado por EEZ Studio en main/ui */
#include "sys_info.h"
#include "panel_model.h"
#include "panel_ui.h"
#include "panel_keypad.h"
#include "panel_cfg_general.h"
#include "panel_cfg_lines.h"
#include "panel_cfg_list.h"
#include "panel_cfg_users.h"
#include "panel_cfg_telegram.h"
#include "panel_cfg_network.h"
#include "panel_cfg_factory.h"
#include "panel_splash.h"
#include "keyboard_es.h"
#include "panel_lang.h"
#include "src/display/lv_display_private.h"   /* lista de pantallas (screens, screen_cnt) */
#include "panel_cfg_reports.h"
#include "panel_cfg_devices.h"
#include "screens.h"
#include "i18n.h"

/* ---- Configuración ---- */
#define INACTIVITY_TIMEOUT_MS DISPLAY_DEFAULT_INACTIVITY_TIMEOUT_MS
#define LOG_MAX_LINES         100        /* líneas máx. en la lista de logs */
#define NAV_DEPTH             8          /* pantallas recordadas para "Volver" */

/* UART con la central */
#define UART_PORT     UART_NUM_2
#define UART_BUF_SIZE 512
/* UART2 header pins on ESP32-S3-Touch-LCD-7 (adjust if your wiring differs) */
#define UART_RX_GPIO  44
#define UART_TX_GPIO  43

/* Trama: [magic u16][len u16][crc16 u16][payload JSON] */
#define FRAME_MAGIC         0x55AA
#define FRAME_MAX_PAYLOAD   2048   /* el emisor usa char json_data[2048] */
#define FRAME_RX_TIMEOUT_MS 300    /* trama a medias sin bytes nuevos -> descartar */

/* Falla de hora: se compara TIMESTAMP de la central con la hora del display */
#define TIME_DIFF_MAX_S        5            /* diferencia máx. tolerada (s) */
#define TIME_VALID_MIN_EPOCH   1704067200LL /* 2024-01-01: antes de esto se asume hora no seteada */
#define TIME_NVS_NAMESPACE     "disp_time"  /* NVS: última hora conocida (sobrevive a reinicios) */
#define TIME_NVS_KEY           "last_ts"
#define TIME_SAVE_PERIOD_S     3600         /* cada cuánto se guarda la hora en NVS */
#define TIME_RESYNC_PERIOD_S   86400        /* cada cuánto se vuelve a poner en hora con la central (24 h) */

/* Zona horaria (formato POSIX TZ): -03:00 sin horario de verano */
#define TIMEZONE_POSIX "<-03>3"

/* Keepalive: cada KEEPALIVE_MS se pregunta la hora a la central */
#define KEEPALIVE_MS  1000
#define KEEPALIVE_CMD "{\"cmdGetData\":\"SSI_TIEMPO\"}"

/* ui_tick() sincroniza variables/flows de EEZ. Corre como timer de LVGL,
 * así se ejecuta dentro de la tarea de LVGL con el lock ya tomado. */
static void eez_ui_tick_cb(lv_timer_t *t)
{
    (void)t;
    ui_tick();
}

static esp_lcd_panel_handle_t g_panel;

static uint32_t last_activity = 0;
static lv_obj_t *cont_scroll = NULL;

static void reset_inactivity_timer(void)
{
    last_activity = lv_tick_get();
    waveshare_rgb_lcd_backlight_on();
}

static void touch_activity_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_PRESSED ||
        code == LV_EVENT_PRESSING ||
        code == LV_EVENT_RELEASED)
    {

        ESP_LOGI("TOUCH", "User activity");

        reset_inactivity_timer();
    }
}

static void inactivity_timer_cb(lv_timer_t *timer)
{
    uint32_t timeout_ms = display_config_get_inactivity_timeout_ms();
    if (timeout_ms == 0) timeout_ms = INACTIVITY_TIMEOUT_MS;
    if (last_activity && lv_tick_elaps(last_activity) >= timeout_ms) {
        ESP_LOGI("TOUCH", "Go to sleep due to inactivity");
        waveshare_rgb_lcd_backlight_off();
        last_activity=0;
    }
}

static void register_touch_activity(void)
{
    lv_indev_t *indev = lv_indev_get_next(NULL);

    while (indev != NULL)
    {

        if (lv_indev_get_type(indev) == LV_INDEV_TYPE_POINTER)
        {

            lv_indev_add_event_cb(
                indev,
                touch_activity_cb,
                LV_EVENT_ALL,
                NULL);

            ESP_LOGI("TOUCH", "Touch activity callback registered");
            return;
        }

        indev = lv_indev_get_next(indev);
    }

    ESP_LOGW("TOUCH", "No pointer input device found");
}

/* La fuente por defecto de LVGL es Montserrat 14 integrada, sin acentos: un texto que no declare
 * fuente (alias de las barras, Logs, teclado, listas).
 * Se la reemplaza en todas las pantallas y capas por la 16 de main/fonts, que si los tiene. */
#define DEFAULT_FONT (&lv_font_montserrat_16)

static void use_accent_font_everywhere(void)
{
    lv_display_t *disp = lv_display_get_default();
    for (uint32_t i = 0; disp && i < disp->screen_cnt; i++)
        lv_obj_set_style_text_font(disp->screens[i], DEFAULT_FONT, 0);
    lv_obj_set_style_text_font(lv_layer_top(), DEFAULT_FONT, 0);
    lv_obj_set_style_text_font(lv_layer_sys(), DEFAULT_FONT, 0);
}

/* Teclados de texto con letras acentuadas (es/pt/it/en). El numerico no cambia. */
static void use_accent_keyboards(void)
{
    lv_obj_t *const keyboards[] = {
        objects.wifi_kb, objects.gen_kb, objects.ln_kb, objects.in_kb, objects.rz_kb, objects.ot_kb,
        objects.us_kb, objects.tg_kb, objects.nw_kb, objects.wz_kb, objects.wd_kb,
    };
    for (size_t i = 0; i < sizeof(keyboards) / sizeof(keyboards[0]); i++)
        keyboard_es_apply(keyboards[i]);
}

static void log_line_to_display(const char *text)
{
    if (cont_scroll == NULL) {
        ESP_LOGW("LOGVIEW", "cont_scroll not ready: %s", text);
        return;
    }

    lv_obj_t *band = lv_obj_create(cont_scroll);
    lv_obj_set_width(band, LV_PCT(100));
    lv_obj_set_height(band, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(band, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(band, 4, 0);
    lv_obj_set_style_pad_all(band, 4, 0);

    uint32_t r = (esp_random() % 156) + 50;
    uint32_t g = (esp_random() % 156) + 50;
    uint32_t bcol = (esp_random() % 156) + 50;
    lv_obj_set_style_bg_color(band, lv_color_make(r, g, bcol), 0);

    lv_obj_t *lbl = lv_label_create(band);
    lv_label_set_long_mode(lbl, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(lbl, LV_PCT(100));
    lv_label_set_text(lbl, text);

    /* Límite de líneas: sin esto la memoria crece sin fin */
    while (lv_obj_get_child_count(cont_scroll) > LOG_MAX_LINES) {
        lv_obj_delete(lv_obj_get_child(cont_scroll, 0));
    }

    lv_obj_scroll_to_view(band, LV_ANIM_ON);
}

void uart_init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, UART_BUF_SIZE * 2, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_TX_GPIO, UART_RX_GPIO, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

/* ---------------------------------------------------------------------------
 * Recepción de tramas de la otra central:
 *   [magic u16 = 0x55AA][len u16][crc16 u16][payload JSON (len bytes)]
 * Todo little-endian (en el cable: AA 55 LL LL CC CC ...).
 * CRC = esp_crc16_le(UINT16_MAX, payload, len), igual que el emisor.
 * ------------------------------------------------------------------------- */

typedef struct __attribute__((packed)) {
    uint16_t magic;
    uint16_t len;
    uint16_t crc16;
} serial_frame_hdr_t;

typedef enum {
    RX_WAIT_MAGIC_LO,   /* esperando 0xAA */
    RX_WAIT_MAGIC_HI,   /* esperando 0x55 */
    RX_HDR,             /* len + crc */
    RX_PAYLOAD,         /* acumulando JSON */
} rx_state_t;

typedef struct {
    rx_state_t         state;
    uint8_t            hdr_buf[sizeof(serial_frame_hdr_t)];
    size_t             hdr_idx;
    serial_frame_hdr_t hdr;
    char               payload[FRAME_MAX_PAYLOAD + 1]; /* +1 para '\0' */
    size_t             pay_idx;
    uint32_t           last_byte_tick;
    uint32_t           frames_ok, crc_errors, len_errors, timeouts;
} frame_rx_t;

/* static: 2 KB fuera del stack de la tarea de LVGL */
static frame_rx_t s_rx;

/* ---- Hora persistente (NVS) ---------------------------------------------
 * Sin RTC, el reloj arranca en 1970. Se guarda la última hora conocida en NVS
 * y se restaura al arrancar (aproximada: no cuenta el tiempo apagado). La hora
 * se verifica con la central: la primera respuesta válida tras el arranque
 * pone el reloj en hora; de ahí en más solo se vigila la diferencia. */
static bool    s_time_synced;      /* ya se puso en hora con la central desde el arranque */
static int64_t s_time_saved_s;     /* esp_timer (s) del último guardado en NVS */
static int64_t s_time_synced_s;    /* esp_timer (s) de la última puesta en hora con la central */

static void time_save_to_nvs(void)
{
    time_t now = time(NULL);
    if (now < TIME_VALID_MIN_EPOCH) return;
    nvs_handle_t h;
    if (nvs_open(TIME_NVS_NAMESPACE, NVS_READWRITE, &h) != ESP_OK) return;
    if (nvs_set_i64(h, TIME_NVS_KEY, (int64_t)now) == ESP_OK) nvs_commit(h);
    nvs_close(h);
    s_time_saved_s = esp_timer_get_time() / 1000000;
}

/* Llamar una vez al arrancar, después de nvs_flash_init() y tzset(). */
static void time_restore_from_nvs(void)
{
    nvs_handle_t h;
    int64_t ts = 0;
    if (nvs_open(TIME_NVS_NAMESPACE, NVS_READONLY, &h) != ESP_OK) return;
    esp_err_t err = nvs_get_i64(h, TIME_NVS_KEY, &ts);
    nvs_close(h);
    if (err != ESP_OK || ts < TIME_VALID_MIN_EPOCH) return;
    if (time(NULL) >= TIME_VALID_MIN_EPOCH) return;   /* ya hay hora válida */

    struct timeval tv = { .tv_sec = (time_t)ts, .tv_usec = 0 };
    settimeofday(&tv, NULL);
    ESP_LOGI("TIME", "hora restaurada desde NVS (aproximada)");
}

static time_t  s_time_expected;    /* hora mandada a la central desde General */
static int64_t s_time_expected_s;  /* esp_timer (s) en que se mando */

static void time_expect(time_t when)
{
    s_time_expected   = when;
    s_time_expected_s = esp_timer_get_time() / 1000000;
}

/* Controla "TIMESTAMP" (epoch, segundos) de la central contra la hora del display.
 * - Primera respuesta tras el arranque, y luego cada TIME_RESYNC_PERIOD_S: pone el
 *   reloj en hora con la central (se limpia la falla) y la guarda en NVS.
 * - Entre resincronizaciones: si difieren más de TIME_DIFF_MAX_S marca la falla
 *   de hora (barra en Main) sin tocar el reloj. Con hora correcta, la guarda en
 *   NVS cada TIME_SAVE_PERIOD_S. */
static void check_time_diff(const char *json)
{
    const char *p = strstr(json, "\"TIMESTAMP\"");
    if (!p || !(p = strchr(p, ':'))) return;
    long long ts = strtoll(p + 1, NULL, 10);

    if (ts < TIME_VALID_MIN_EPOCH) {            /* la central no tiene hora válida */
        panel_model_set_time_diff(0, false, false);
        return;
    }

    int64_t up_s = esp_timer_get_time() / 1000000;
    if (!s_time_synced || up_s - s_time_synced_s >= TIME_RESYNC_PERIOD_S) {
        long long adj = ts - (long long)time(NULL);
        struct timeval tv = { .tv_sec = (time_t)ts, .tv_usec = 0 };
        settimeofday(&tv, NULL);
        if (s_time_synced) ESP_LOGI("TIME", "hora resincronizada con la central (ajuste %+lld s)", adj);
        else               ESP_LOGI("TIME", "hora puesta con la central");
        s_time_synced   = true;
        s_time_synced_s = up_s;
        time_save_to_nvs();
        panel_model_set_time_diff(0, true, false);
        return;
    }

    long long diff = ts - (long long)time(NULL);
    bool fault = diff > TIME_DIFF_MAX_S || diff < -TIME_DIFF_MAX_S;
    /* La central tomo la hora editada en General: resincronizar en la proxima trama.
     * Si la rechazo, su hora no cambia y aca no pasa nada. */
    if (fault && s_time_expected && up_s - s_time_expected_s < 30 &&
        ts >= s_time_expected && ts < s_time_expected + 30) {
        s_time_expected = 0;
        s_time_synced = false;
        return;
    }
    if (fault != panel_model_get()->time_fault) {
        /* El formato de ESP_LOGx debe ser literal: no se puede elegir con "?:" */
        if (fault) ESP_LOGW("TIME", "falla de hora: central %+lld s respecto del display", diff);
        else       ESP_LOGI("TIME", "hora de la central y del display coinciden (%+lld s)", diff);
    }
    panel_model_set_time_diff((int32_t)diff, true, fault);

    /* Solo se guarda una hora confiable (sin falla) */
    if (!fault && up_s - s_time_saved_s >= TIME_SAVE_PERIOD_S)
        time_save_to_nvs();
}

/* Se llama con una trama válida. Corre dentro de un timer de LVGL,
 * así que se puede tocar la UI directamente. */
static void on_frame_payload(const char *json, size_t len)
{
    /* Antes del keepalive: cfgGeneral también trae "TIEMPO" */
    panel_cfg_general_feed(json, len);
    panel_splash_feed(json);
    panel_cfg_lines_feed(json, len);
    panel_cfg_list_feed(json, len);
    panel_cfg_users_feed(json, len);
    panel_cfg_telegram_feed(json, len);
    panel_cfg_network_feed(json, len);
    panel_cfg_factory_feed(json, len);
    panel_cfg_reports_feed(json, len);
    sys_info_feed(json, len);

    /* Informacion de la central: se muestra en Sistema, no en Logs */
    if (strstr(json, "\"uptime_s\"")) {
        panel_model_feed(json, len, lv_tick_get());
        return;
    }
    panel_cfg_devices_feed(json, len);

    /* La central responde {"RESULT":"OK"} a CADA comando, tambien al pedido de hora
     * (1 por segundo): cuenta como trama viva pero no se muestra en Logs. Un ERROR si. */
    if (len < 40 && strstr(json, "\"RESULT\"") && strstr(json, "\"OK\"")) {
        panel_model_feed(json, len, lv_tick_get());
        return;
    }

    /* Reportes: tramas largas, no van a la pantalla Logs */
    if (strstr(json, "\"REPORTES\"")) {
        panel_model_feed(json, len, lv_tick_get());
        return;
    }

    /* Red de la central: trae claves WiFi, la trama no se loguea */
    if (strstr(json, "\"cfgWifi\"")) {
        panel_model_feed(json, len, lv_tick_get());
        ESP_LOGI("RX", "configuracion de red recibida");
        return;
    }

    /* Telegram: el token es secreto, la trama no se loguea */
    if (strstr(json, "\"cfgTelegram\"")) {
        panel_model_feed(json, len, lv_tick_get());
        ESP_LOGI("RX", "configuracion de Telegram recibida");
        return;
    }

    /* Usuarios: base64 se decodifica facil, la trama no se loguea */
    if (strstr(json, "\"USR\"")) {
        panel_model_feed(json, len, lv_tick_get());
        ESP_LOGI("RX", "usuarios recibidos");
        return;
    }

    /* Respuesta al keepalive ({"TIEMPO":...,"MAC":...,"TIMESTAMP":...}), llega
     * cada 1 s: renueva la conexión y controla la diferencia de hora; no se loguea. */
    if (strstr(json, "\"TIEMPO\"")) {
        panel_model_feed(json, len, lv_tick_get());
        check_time_diff(json);
        return;
    }
    ESP_LOGI("RX", "JSON(%u): %.*s", (unsigned)len, (int)len, json);
    log_line_to_display(json);
    int upd = panel_model_feed(json, len, lv_tick_get());
    char summary[256];
    panel_model_summary(upd, summary, sizeof(summary));
    ESP_LOGI("RX", "%s", summary);
    log_line_to_display(summary);
}

static void frame_rx_feed(frame_rx_t *d, uint8_t b)
{
    switch (d->state) {
    case RX_WAIT_MAGIC_LO:
        if (b == (FRAME_MAGIC & 0xFF)) {
            d->hdr_buf[0] = b;
            d->hdr_idx = 1;
            d->state = RX_WAIT_MAGIC_HI;
        }
        break;

    case RX_WAIT_MAGIC_HI:
        if (b == (FRAME_MAGIC >> 8)) {
            d->hdr_buf[1] = b;
            d->hdr_idx = 2;
            d->state = RX_HDR;
        } else if (b != (FRAME_MAGIC & 0xFF)) {
            d->state = RX_WAIT_MAGIC_LO;   /* si es otro 0xAA, seguimos esperando 0x55 */
        }
        break;

    case RX_HDR:
        d->hdr_buf[d->hdr_idx++] = b;
        if (d->hdr_idx == sizeof(serial_frame_hdr_t)) {
            memcpy(&d->hdr, d->hdr_buf, sizeof(d->hdr));
            if (d->hdr.len == 0 || d->hdr.len > FRAME_MAX_PAYLOAD) {
                d->len_errors++;
                ESP_LOGW("RX", "len inválido: %u", d->hdr.len);
                d->state = RX_WAIT_MAGIC_LO;
                break;
            }
            d->pay_idx = 0;
            d->state = RX_PAYLOAD;
        }
        break;

    case RX_PAYLOAD:
        d->payload[d->pay_idx++] = (char)b;
        if (d->pay_idx >= d->hdr.len) {
            d->payload[d->pay_idx] = '\0';
            uint16_t crc = esp_crc16_le(UINT16_MAX, (const uint8_t *)d->payload, d->hdr.len);
            if (crc == d->hdr.crc16) {
                d->frames_ok++;
                on_frame_payload(d->payload, d->hdr.len);
            } else {
                d->crc_errors++;
                ESP_LOGW("RX", "CRC malo: calc=%04X hdr=%04X", crc, d->hdr.crc16);
            }
            d->state = RX_WAIT_MAGIC_LO;
        }
        break;
    }
}

/* Timer de LVGL (cada 50 ms): lee lo que haya SIN bloquear y alimenta el decodificador. */
static void uart_poll_timer_cb(lv_timer_t *timer)
{
    static uint8_t data[UART_BUF_SIZE];
    static bool inited = false;
    (void)timer;

    if (!inited) {
        uart_init();
        memset(&s_rx, 0, sizeof(s_rx));
        panel_model_init();
        s_rx.state = RX_WAIT_MAGIC_LO;
        inited = true;
        ESP_LOGI("UART", "UART initialized on port %d, RX=%d, TX=%d", (int)UART_PORT, UART_RX_GPIO, UART_TX_GPIO);
        log_line_to_display(T("UART: esperando tramas"));
    }

    /* Trama cortada (se perdieron bytes): volver a buscar el inicio */
    if (s_rx.state != RX_WAIT_MAGIC_LO &&
        lv_tick_elaps(s_rx.last_byte_tick) > FRAME_RX_TIMEOUT_MS) {
        s_rx.timeouts++;
        ESP_LOGW("RX", "timeout en trama (estado %d, %u/%u bytes)",
                 s_rx.state, (unsigned)s_rx.pay_idx, s_rx.hdr.len);
        s_rx.state = RX_WAIT_MAGIC_LO;
    }

    int len;
    /* timeout 0: nunca bloquea la tarea de LVGL */
    while ((len = uart_read_bytes(UART_PORT, data, sizeof(data), 0)) > 0) {
        s_rx.last_byte_tick = lv_tick_get();
        for (int i = 0; i < len; i++) {
            frame_rx_feed(&s_rx, data[i]);
        }
    }
}

/* Envía un JSON por UART con el formato de trama de frame_rx_feed:
 * [hdr: magic 0x55AA | len | crc16][JSON]. Devuelve true si salió completo.
 * Sin log en pantalla (la usa también el keepalive, cada 1 s). */
static bool uart_send_json(const char *msg)
{
    serial_frame_hdr_t hdr;
    hdr.magic = FRAME_MAGIC;
    hdr.len   = (uint16_t)strlen(msg);
    hdr.crc16 = esp_crc16_le(UINT16_MAX, (const uint8_t *)msg, hdr.len);

    int n = uart_write_bytes(UART_PORT, (const char *)&hdr, sizeof(hdr));
    n += uart_write_bytes(UART_PORT, msg, hdr.len);
    bool ok = n == (int)(sizeof(hdr) + hdr.len);

    if (ok) ESP_LOGD("UART", "Enviado %s", msg);
    else    ESP_LOGW("UART", "Error enviando %s", msg);
    return ok;
}

/* Keepalive con la central: cada 1 s pregunta la hora. La respuesta
 * ({"TIEMPO":...}) pasa por on_frame_payload y renueva last_rx_ms; si la
 * central deja de contestar, panel_ui muestra "Sin conexion con la central". */

static void keepalive_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    uart_send_json(KEEPALIVE_CMD);
}

/* ---- Acciones del encabezado (spec 001, etapas 7-8). Textos de dictionary.js ---- */
static void enviar_ack_cb(lv_event_t *e)
{
    (void)e;
    panel_ui_button_cooldown(objects.btn_ack);
    /* Feedback: el botón queda bloqueado (cooldown); sin avisos */
    uart_send_json("{\"cmdACK\":{}}");
}

static void do_reset(void *arg)
{
    (void)arg;
    panel_ui_button_cooldown(objects.btn_reset);
    uart_send_json("{\"cmdReset\":{}}");
    panel_ui_set_unknown();          /* gris hasta el próximo estado (como el widget) */
}

static void do_test(void *arg)
{
    (void)arg;
    panel_ui_button_cooldown(objects.btn_test);
    uart_send_json("{\"cmdTest\":{}}");
}

static void go_screen(enum ScreensEnum id)
{
    eez_flow_set_screen(id, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0);
}

/* Historial de pantallas para "Volver". Se registra con SCREEN_LOADED, así
 * cuenta también los cambios hechos por flows de EEZ (botones de Main). */
static enum ScreensEnum nav_stack[NAV_DEPTH];
static int nav_n;
static enum ScreensEnum nav_cur = SCREEN_ID_MAIN;
static bool nav_going_back;

static void screen_loaded_cb(lv_event_t *e)
{
    enum ScreensEnum id = (enum ScreensEnum)(intptr_t)lv_event_get_user_data(e);
    if (id == nav_cur) return;
    if (nav_going_back) {
        nav_going_back = false;
    } else if (id == SCREEN_ID_MAIN) {
        nav_n = 0;                       /* Main es la raíz: historial vacío */
    } else {
        if (nav_n == NAV_DEPTH) {        /* lleno: descarta el más viejo */
            memmove(nav_stack, nav_stack + 1, sizeof(nav_stack[0]) * (NAV_DEPTH - 1));
            nav_n--;
        }
        nav_stack[nav_n++] = nav_cur;
    }
    nav_cur = id;
}

static void back_cb(lv_event_t *e)
{
    (void)e;
    enum ScreensEnum to = nav_n > 0 ? nav_stack[--nav_n] : SCREEN_ID_MAIN;
    nav_going_back = true;
    go_screen(to);
}

static void nav_init(void)
{
    struct { lv_obj_t *scr; enum ScreensEnum id; } s[] = {
        { objects.main, SCREEN_ID_MAIN }, { objects.logs, SCREEN_ID_LOGS },
        { objects.sys_info, SCREEN_ID_SYS_INFO }, { objects.wifi, SCREEN_ID_WIFI },
        { objects.config, SCREEN_ID_CONFIG }, { objects.general, SCREEN_ID_GENERAL },
        { objects.lines, SCREEN_ID_LINES },
        { objects.inputs, SCREEN_ID_INPUTS }, { objects.rob_zones, SCREEN_ID_ROB_ZONES },
        { objects.outputs, SCREEN_ID_OUTPUTS }, { objects.users, SCREEN_ID_USERS },
        { objects.telegram, SCREEN_ID_TELEGRAM },
        { objects.network, SCREEN_ID_NETWORK },
        { objects.reports, SCREEN_ID_REPORTS },
        { objects.wireless_zones, SCREEN_ID_WIRELESS_ZONES }, { objects.devices, SCREEN_ID_DEVICES },
    };
    for (size_t i = 0; i < sizeof(s) / sizeof(s[0]); i++)
        if (s[i].scr)
            lv_obj_add_event_cb(s[i].scr, screen_loaded_cb, LV_EVENT_SCREEN_LOADED, (void *)(intptr_t)s[i].id);

    lv_obj_t *backs[] = { objects.logs_back, objects.sys_back, objects.wifi_back, objects.cfg_back, objects.gen_back, objects.ln_back,
                          objects.in_back, objects.rz_back, objects.ot_back,
                          objects.us_back, objects.tg_back, objects.nw_back, objects.rp_back,
                          objects.wz_back, objects.wd_back };
    for (size_t i = 0; i < sizeof(backs) / sizeof(backs[0]); i++)
        if (backs[i]) lv_obj_add_event_cb(backs[i], back_cb, LV_EVENT_CLICKED, NULL);
}

static void do_config(void *arg) { (void)arg; go_screen(SCREEN_ID_CONFIG); }
static void btn_reset_cb(lv_event_t *e)  { (void)e; panel_keypad_open(1, do_reset, NULL); }
static void btn_test_cb(lv_event_t *e)   { (void)e; panel_keypad_open(1, do_test, NULL); }
static void btn_config_cb(lv_event_t *e) { (void)e; panel_keypad_open(2, do_config, NULL); }

static void factory_done(void) { go_screen(SCREEN_ID_MAIN); }

/* Pantalla Config: el destino va en user_data */
static void cfg_nav_cb(lv_event_t *e)
{
    go_screen((enum ScreensEnum)(intptr_t)lv_event_get_user_data(e));
}

void app_main(void)
{
    const esp_lv_adapter_rotation_t rotation = ESP_LV_ADAPTER_ROTATE_0;
    const esp_lv_adapter_tear_avoid_mode_t tear_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_DEFAULT_RGB;

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_touch_handle_t touch_handle = NULL;

    /* Zona horaria: localtime() muestra hora local en vez de UTC */
    setenv("TZ", TIMEZONE_POSIX, 1);
    tzset();

    /* Wi-Fi primero: necesita RAM interna contigua que el LCD/LVGL consumen después */
    ESP_ERROR_CHECK(nvs_flash_init());
    time_restore_from_nvs();
    i18n_init();               /* antes de ui_init: EEZ traduce al crear las pantallas */
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_init();

    ESP_ERROR_CHECK(waveshare_esp32_s3_rgb_lcd_init(tear_mode, rotation, &panel_handle, &touch_handle));
    g_panel = panel_handle;
    ESP_ERROR_CHECK(waveshare_rgb_lcd_backlight_on());

    esp_lv_adapter_config_t adapter_config = ESP_LV_ADAPTER_DEFAULT_CONFIG();
//    adapter_config.task_stack_size = 12 * 1024;
    adapter_config.stack_in_psram = true;
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter_config));

    esp_lv_adapter_display_config_t disp_config = ESP_LV_ADAPTER_DISPLAY_RGB_DEFAULT_CONFIG(
        panel_handle, NULL, EXAMPLE_LCD_H_RES, EXAMPLE_LCD_V_RES, rotation);
    disp_config.profile.use_psram = true;
    lv_display_t *disp = esp_lv_adapter_register_display(&disp_config);
    assert(disp != NULL);

    if (touch_handle != NULL)
    {
        esp_lv_adapter_touch_config_t touch_config = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(disp, touch_handle);
        lv_indev_t *touch = esp_lv_adapter_register_touch(&touch_config);
        assert(touch != NULL);

        /* Register global touch monitoring */
        register_touch_activity();
    }

    ESP_ERROR_CHECK(esp_lv_adapter_start());

    display_config_load();

    /* Interfaz de EEZ Studio */
    if (esp_lv_adapter_lock(-1) == ESP_OK)
    {
        ui_init();
        use_accent_font_everywhere();
        use_accent_keyboards();
        i18n_translate_placeholders();
        lv_timer_create(eez_ui_tick_cb, 33, NULL);
        wifi_config_bind_eez();

        /* Logs por UART en el contenedor "lista_logs" diseñado en EEZ */
        cont_scroll = objects.lista_logs;
        lv_obj_set_flex_flow(cont_scroll, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollbar_mode(cont_scroll, LV_SCROLLBAR_MODE_AUTO);
        lv_timer_create(uart_poll_timer_cb, 50, NULL);
        lv_timer_create(keepalive_timer_cb, KEEPALIVE_MS, NULL);

        /* Encabezado Main (spec 001, etapa 2). ACK directo; Reset/Test/Config
         * pasarán por el teclado PIN en la etapa 7. */
        lv_obj_add_event_cb(objects.btn_ack, enviar_ack_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(objects.btn_reset, btn_reset_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(objects.btn_test, btn_test_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(objects.btn_config, btn_config_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(objects.cfg_wifi, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_WIFI);
        lv_obj_add_event_cb(objects.cfg_sysinfo, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_SYS_INFO);
        lv_obj_add_event_cb(objects.cfg_logs, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_LOGS);
        panel_cfg_general_init(uart_send_json, time_expect);
        sys_info_start(uart_send_json);
        panel_cfg_lines_init(uart_send_json);
        panel_cfg_list_init(uart_send_json);
        panel_cfg_users_init(uart_send_json);
        panel_cfg_telegram_init(uart_send_json);
        panel_cfg_network_init(uart_send_json);
        panel_cfg_factory_init(uart_send_json, factory_done);
        panel_cfg_reports_init(uart_send_json);
        panel_cfg_devices_init(uart_send_json);
        lv_obj_add_event_cb(objects.cfg_wzones, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_WIRELESS_ZONES);
        lv_obj_add_event_cb(objects.cfg_devices, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_DEVICES);
        lv_obj_add_event_cb(objects.cfg_reports, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_REPORTS);
        lv_obj_add_event_cb(objects.cfg_network, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_NETWORK);
        lv_obj_add_event_cb(objects.cfg_telegram, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_TELEGRAM);
        lv_obj_add_event_cb(objects.cfg_users, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_USERS);
        lv_obj_add_event_cb(objects.cfg_inputs, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_INPUTS);
        lv_obj_add_event_cb(objects.cfg_zones, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_ROB_ZONES);
        lv_obj_add_event_cb(objects.cfg_outputs, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_OUTPUTS);
        lv_obj_add_event_cb(objects.cfg_lines, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_LINES);
        lv_obj_add_event_cb(objects.cfg_general, cfg_nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SCREEN_ID_GENERAL);
        panel_lang_init();
        nav_init();
        panel_ui_start();
        panel_splash_start(uart_send_json);

        last_activity = lv_tick_get();
        lv_timer_create(inactivity_timer_cb, 1000, NULL);

        esp_lv_adapter_unlock();
    }
}
