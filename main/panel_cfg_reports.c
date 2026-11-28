/* Pantalla "Reports" (web /settings/reports). Diseno en EEZ Studio.
 *
 * La central entrega los registros de a 15, del mas nuevo al mas viejo: cada
 * {"cmdGetData":"SSI_GETREPORTES"} devuelve los siguientes. "restart":true pide
 * empezar de nuevo (lo entiende el puente; la central lo ignora). Las paginas
 * recibidas se guardan para volver hacia los mas nuevos sin pedirlas otra vez.
 * No hay reintento automatico: repetir el pedido saltearia una pagina.
 * Textos sin acentos: las fuentes Montserrat de LVGL no los incluyen. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cJSON.h"
#include "panel_cfg_reports.h"
#include "screens.h"

#define PAGE_ROWS         15     /* filas que entran en la pantalla */
#define MAX_PAGES         20     /* paginas guardadas en memoria */
#define WAIT_TIMEOUT_MS   25000  /* el puente baja toda la lista: tarda */
#define COLUMN_CHARS      1024   /* texto de una columna */

/* Codigos de "number" y "type" de la central */
#define NUM_LOCAL         253
#define NUM_REMOTE        254
#define NUM_BOOTLOADER    255
#define TYPE_BOOTLOADER   5

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

static const char *const STATES[] = {   /* statusLyE de la web */
    "Normal", "Alarma", "Alarma", "Pre alarma", "Alarma Tecnica", "Falla",
    "Linea abierta", "Linea en corto", "Excluida", "Pulsador de Descarga Manual PDM",
    "Aceptacion", "Reset", "Aborto", "Sistema inicializado", "Silenciar sirena",
    "Bateria baja", "Bateria completa", "Falla alimentacion", "Alimentacion OK", "Robo",
    "Keep Alive", "Puerta Abierta", "Presencia", "Temperatura",
    "Baja Presion Cilindro / Red", "Corte de Suministro", "Evacuacion", "Modo Manual",
    "Test", "Modo Automatico", "Test Desactivado", "Test Activado",
};
static const char *const RESET_REASONS[] = {   /* "Reset de ESP: ..." */
    "Desconocido", "Encendido", "Pin externo", "Reinicio por software", "Panico/excepcion",
    "Watchdog de interrupcion", "Watchdog de tarea", "Otro watchdog",
    "Reinicio tras deep sleep", "Brownout", "Reinicio por SDIO", "Reinicio por USB",
    "Reinicio por JTAG", "Error de efuse", "Glitch de alimentacion", "Bloqueo de CPU",
};
static const char *const TYPES[] = { "Sistema", "Entrada", "Linea", "Inalambrico", "Robo" };

static struct {
    bool open;
    lv_timer_t *wait;           /* != NULL: esperando una pagina */
    cJSON *pages[MAX_PAGES];
    int n_pages, idx, total;
    bool first;                 /* el pedido en curso es el primero */
} p;

static panel_cfg_send_t s_send;

static void set_enabled(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else    lv_obj_add_state(obj, LV_STATE_DISABLED);
}

/* Registros en las paginas anteriores a "page" */
static int rows_before(int page)
{
    int n = 0;
    for (int i = 0; i < page; i++) n += cJSON_GetArraySize(p.pages[i]);
    return n;
}

static void update_buttons(void)
{
    bool idle = !p.wait;
    bool cached_older = p.idx + 1 < p.n_pages;
    bool more = p.n_pages > 0 && p.n_pages < MAX_PAGES && rows_before(p.n_pages) < p.total;
    set_enabled(objects.rp_newer, idle && p.idx > 0);
    set_enabled(objects.rp_older, idle && (cached_older || more));
    set_enabled(objects.rp_refresh, idle);
}

static int jnum(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsNumber(v) ? v->valueint : 0;
}

/* "date": microsegundos desde 1970, numero (API) o texto (serie de la central) */
static void format_date(const cJSON *rec, char *out, size_t size)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(rec, "date");
    int64_t us = cJSON_IsString(v) ? strtoll(v->valuestring, NULL, 10)
               : cJSON_IsNumber(v) ? (int64_t)v->valuedouble : 0;
    time_t secs = (time_t)(us / 1000000);
    struct tm tm;
    if (us <= 0 || !localtime_r(&secs, &tm) || !strftime(out, size, "%d/%m/%Y %H:%M:%S", &tm))
        snprintf(out, size, "-");
}

static void format_row(const cJSON *rec, char *origin, size_t o_size, char *state, size_t s_size)
{
    int type = jnum(rec, "type"), number = jnum(rec, "number"), status = jnum(rec, "status");
    bool boot = type == TYPE_BOOTLOADER || number == NUM_BOOTLOADER;

    char num[16];
    switch (number) {
    case NUM_LOCAL:      snprintf(num, sizeof(num), "Local"); break;
    case NUM_REMOTE:     snprintf(num, sizeof(num), "Remoto"); break;
    case NUM_BOOTLOADER: snprintf(num, sizeof(num), "Bootloader"); break;
    case 15:             snprintf(num, sizeof(num), "M7IN (1)"); break;
    case 16:             snprintf(num, sizeof(num), "M7IN (2)"); break;
    case 17:             snprintf(num, sizeof(num), "MR3 (1)"); break;
    case 18:             snprintf(num, sizeof(num), "MR3 (2)"); break;
    default:             snprintf(num, sizeof(num), "%d", number); break;
    }
    if (boot && number == 0) snprintf(num, sizeof(num), "Bootloader");

    if (boot)                                             snprintf(origin, o_size, "Sistema - %s", num);
    else if (type >= 0 && type < (int)COUNT_OF(TYPES))    snprintf(origin, o_size, "%s - %s", TYPES[type], num);
    else                                                  snprintf(origin, o_size, "%d - %s", type, num);

    if (boot && status >= 0 && status < (int)COUNT_OF(RESET_REASONS))
        snprintf(state, s_size, "Reset: %s", RESET_REASONS[status]);
    else if (!boot && status >= 0 && status < (int)COUNT_OF(STATES))
        snprintf(state, s_size, "%s", STATES[status]);
    else
        snprintf(state, s_size, "%d", status);
}

static void append(char *column, const char *text)
{
    size_t len = strlen(column);
    snprintf(column + len, COLUMN_CHARS - len, "%s%s", len ? "\n" : "", text);
}

static void clear_table(void)
{
    lv_label_set_text(objects.rp_date, "");
    lv_label_set_text(objects.rp_origin, "");
    lv_label_set_text(objects.rp_state, "");
}

static void show_page(void)
{
    /* static: fuera del stack de la tarea de LVGL */
    static char dates[COLUMN_CHARS], origins[COLUMN_CHARS], states[COLUMN_CHARS];
    dates[0] = origins[0] = states[0] = '\0';

    const cJSON *page = p.pages[p.idx], *rec;
    int rows = 0;
    cJSON_ArrayForEach(rec, page) {
        if (rows++ >= PAGE_ROWS) break;
        char date[24], origin[32], state[48];
        format_date(rec, date, sizeof(date));
        format_row(rec, origin, sizeof(origin), state, sizeof(state));
        append(dates, date);
        append(origins, origin);
        append(states, state);
    }
    lv_label_set_text(objects.rp_date, dates);
    lv_label_set_text(objects.rp_origin, origins);
    lv_label_set_text(objects.rp_state, states);

    if (!cJSON_GetArraySize(page))
        lv_label_set_text(objects.rp_status, "Sin registros");
    else
        lv_label_set_text_fmt(objects.rp_status, "%d a %d de %d", rows_before(p.idx) + 1,
                              rows_before(p.idx + 1), p.total);
}

static void stop_waiting(void)
{
    if (p.wait) lv_timer_delete(p.wait);
    p.wait = NULL;
}

static void timeout_cb(lv_timer_t *t)
{
    (void)t;
    stop_waiting();
    lv_label_set_text(objects.rp_status, "Sin respuesta: tocar Actualizar");
    update_buttons();
}

static void request_page(bool restart)
{
    stop_waiting();
    p.first = restart;
    lv_label_set_text(objects.rp_status, "Cargando...");
    if (s_send(restart ? "{\"cmdGetData\":\"SSI_GETREPORTES\",\"restart\":true}"
                       : "{\"cmdGetData\":\"SSI_GETREPORTES\"}"))
        p.wait = lv_timer_create(timeout_cb, WAIT_TIMEOUT_MS, NULL);
    else
        lv_label_set_text(objects.rp_status, "Error al enviar");
    update_buttons();
}

static void drop_pages(void)
{
    for (int i = 0; i < p.n_pages; i++) cJSON_Delete(p.pages[i]);
    p.n_pages = p.idx = p.total = 0;
}

static void reload(void)
{
    drop_pages();
    clear_table();
    request_page(true);
}

static void refresh_cb(lv_event_t *e)
{
    (void)e;
    if (p.open && !p.wait) reload();
}

static void newer_cb(lv_event_t *e)
{
    (void)e;
    if (!p.open || p.wait || p.idx == 0) return;
    p.idx--;
    show_page();
    update_buttons();
}

static void older_cb(lv_event_t *e)
{
    (void)e;
    if (!p.open || p.wait) return;
    if (p.idx + 1 < p.n_pages) {
        p.idx++;
        show_page();
        update_buttons();
    } else if (p.n_pages > 0 && p.n_pages < MAX_PAGES) {
        request_page(false);
    }
}

static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.open) return;
    stop_waiting();
    drop_pages();
    memset(&p, 0, sizeof(p));
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    p.open = true;
    reload();
}

void panel_cfg_reports_feed(const char *json, size_t len)
{
    if (!p.open || !p.wait) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "REPORTES");
    if (cJSON_IsArray(list) && p.n_pages < MAX_PAGES) {
        stop_waiting();
        /* La central directa no admite "restart": avisar si no es el comienzo */
        const cJSON *part = cJSON_GetObjectItemCaseSensitive(root, "logsSentPart");
        bool not_newest = p.first && cJSON_IsNumber(part) && part->valueint > 0;
        p.total = jnum(root, "totalLogs");
        p.pages[p.n_pages] = cJSON_DetachItemViaPointer(root, list);
        p.idx = p.n_pages++;
        show_page();
        if (not_newest)
            lv_label_set_text(objects.rp_status, "No empieza en el mas nuevo");
        update_buttons();
    }
    cJSON_Delete(root);
}

void panel_cfg_reports_init(panel_cfg_send_t send)
{
    s_send = send;
    lv_obj_add_event_cb(objects.rp_newer, newer_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.rp_older, older_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.rp_refresh, refresh_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.reports, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.reports, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
