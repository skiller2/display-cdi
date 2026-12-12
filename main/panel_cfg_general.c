/* Logica de la pantalla "General" (igual a la web /settings/general).
 * El diseno esta en EEZ Studio (pantalla General); aca solo carga y guardado. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cJSON.h"
#include "panel_cfg_general.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS     400    /* entre pedidos: la central lee una trama por vez */
#define LOAD_TIMEOUT  8      /* periodos sin datos -> reintentar / avisar */
#define SAVE_TIMEOUT  15     /* periodos sin RESULT -> avisar */
#define MAX_PAYLOAD   2048
#define FORM_H        416    /* alto de gen_form en EEZ */
#define FORM_H_KB     196    /* alto con el teclado visible (y de gen_kb - y de gen_form) */

enum { F_NAME, F_MANUAL, F_EXTINGUISHER, F_LOCATION, F_URLCLOUD, F_NOTES, F_COUNT };
enum { S_FILTER, S_RELES, S_COUNT };

static const char *const FIELDS[F_COUNT] = {
    "NAME", "MANUAL", "EXTINGUISHER", "LOCATION", "URLCLOUD", "NOTES",
};
static const char *const SWITCHES[S_COUNT] = { "FILTER-ANLINES", "RELES-CORTE" };

/* Widgets de EEZ (se completan en panel_cfg_general_init) */
static lv_obj_t *s_ta[F_COUNT], *s_cb[S_COUNT];

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *loaded;           /* cfgGeneral recibido: se envia solo lo que cambio */
    bool has_lye;
    bool time_save;          /* el RESULT pendiente es de fecha y hora */
    time_t now;              /* ultima hora recibida de la central */
    lv_obj_t *dlg;           /* editor de fecha y hora (NULL: cerrado) */
    int ticks, save_ticks;   /* save_ticks > 0: esperando RESULT */
} p;

static panel_cfg_send_t s_send;
static void (*s_time_set)(time_t);

/* Ruedas del editor de fecha y hora */
enum { R_DAY, R_MONTH, R_YEAR, R_HOUR, R_MIN, R_COUNT };
#define YEAR_MIN  2024
#define YEAR_MAX  2060
static lv_obj_t *s_roller[R_COUNT];

static void set_status(const char *text)
{
    lv_label_set_text(objects.gen_status, text);
}

static void request(void)
{
    if (!p.loaded)        s_send("{\"cmdGetData\":\"SSI_CONFIGRAL\"}");
    else if (!p.has_lye)  s_send("{\"cmdGetData\":\"SSI_CANTLI\"}");
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    if (p.save_ticks && --p.save_ticks == 0) {
        set_status(T("Sin respuesta al guardar"));
        lv_obj_remove_state(objects.gen_save, LV_STATE_DISABLED);
    }
    if (++p.ticks % LOAD_TIMEOUT == 0) {      /* reintentar lo que falte */
        if (!p.loaded) set_status(T("Sin datos de la central, reintentando..."));
        request();
    }
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.gen_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.gen_form, FORM_H);
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    lv_keyboard_set_textarea(objects.gen_kb, ta);
    lv_obj_remove_flag(objects.gen_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.gen_form, FORM_H_KB);
    lv_obj_update_layout(objects.gen_form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

/* Al salir de la pantalla */
static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.timer) return;
    if (p.dlg) lv_obj_delete(p.dlg);
    lv_timer_delete(p.timer);
    cJSON_Delete(p.loaded);
    memset(&p, 0, sizeof(p));
}

/* Al entrar: formulario vacio y pedir datos */
static void open_cb(lv_event_t *e)
{
    close_cb(e);
    for (int i = 0; i < F_COUNT; i++) lv_textarea_set_text(s_ta[i], "");
    for (int i = 0; i < S_COUNT; i++) lv_obj_remove_state(s_cb[i], LV_STATE_CHECKED);
    lv_label_set_text(objects.gen_time, T("Fecha y Hora: -"));
    lv_label_set_text(objects.gen_lye, "-");
    lv_label_set_text(objects.gen_info, "-");
    lv_obj_add_state(objects.gen_save, LV_STATE_DISABLED);   /* hasta tener datos */
    hide_keyboard();
    lv_obj_scroll_to_y(objects.gen_form, 0, LV_ANIM_OFF);
    set_status(T("Cargando..."));
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

/* La central arma su JSON sin escapar: comillas, \ y saltos de línea lo rompen */
static char *clean_text(const char *src)
{
    char *s = strdup(src);
    if (!s) return NULL;
    for (char *c = s; *c; c++) {
        if (*c == '"') *c = '\'';
        else if (*c == '\\') *c = '/';
        else if ((unsigned char)*c < 0x20) *c = ' ';
    }
    return s;
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded) return;
    hide_keyboard();

    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON *cfg = cJSON_AddObjectToObject(set, "cfgGeneral");
    for (int i = 0; i < F_COUNT; i++) {
        const cJSON *old = cJSON_GetObjectItemCaseSensitive(p.loaded, FIELDS[i]);
        const char *now = lv_textarea_get_text(s_ta[i]);
        if (cJSON_IsString(old) && strcmp(old->valuestring, now) == 0) continue;
        char *s = clean_text(now);
        if (s) cJSON_AddStringToObject(cfg, FIELDS[i], s);
        free(s);
    }
    for (int i = 0; i < S_COUNT; i++) {
        bool old = cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p.loaded, SWITCHES[i]));
        bool now = lv_obj_has_state(s_cb[i], LV_STATE_CHECKED);
        if (old != now) cJSON_AddBoolToObject(cfg, SWITCHES[i], now);
    }

    if (!cfg->child) {
        set_status(T("Sin cambios"));
    } else {
        char *txt = cJSON_PrintUnformatted(msg);
        if (!txt || strlen(txt) > MAX_PAYLOAD) {
            set_status(T("Texto demasiado largo"));
        } else if (s_send(txt)) {
            set_status(T("Guardando..."));
            p.time_save = false;
            p.save_ticks = SAVE_TIMEOUT;
            lv_obj_add_state(objects.gen_save, LV_STATE_DISABLED);
        } else {
            set_status(T("Error al enviar"));
        }
        cJSON_free(txt);
    }
    cJSON_Delete(msg);
}

/* ---- Editor de fecha y hora ---------------------------------------------- */
static void dlg_close(void)
{
    if (p.dlg) lv_obj_delete(p.dlg);
    p.dlg = NULL;
}

static void dlg_cancel_cb(lv_event_t *e)
{
    (void)e;
    dlg_close();
}

static int roller_value(int i, int first)
{
    return first + (int)lv_roller_get_selected(s_roller[i]);
}

static void dlg_save_cb(lv_event_t *e)
{
    (void)e;
    static const int DAYS[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int year = roller_value(R_YEAR, YEAR_MIN), month = roller_value(R_MONTH, 1);
    int day = roller_value(R_DAY, 1);
    int max = DAYS[month - 1] + (month == 2 && year % 4 == 0);
    struct tm tm = {
        .tm_year = year - 1900, .tm_mon = month - 1, .tm_mday = day > max ? max : day,
        .tm_hour = roller_value(R_HOUR, 0), .tm_min = roller_value(R_MIN, 0),
    };
    time_t when = mktime(&tm);              /* hora local -> epoch */
    dlg_close();

    char msg[96];
    snprintf(msg, sizeof(msg), "{\"cmdSetData\":{\"cfgGeneral\":{\"DATE-TIME\":%lld}}}",
             (long long)when);
    if (!s_send(msg)) {
        set_status(T("Error al enviar"));
        return;
    }
    s_time_set(when);
    set_status(T("Guardando..."));
    p.time_save = true;
    p.save_ticks = SAVE_TIMEOUT;
    lv_obj_add_state(objects.gen_save, LV_STATE_DISABLED);
}

/* Rueda con los numeros first..last */
static lv_obj_t *add_roller(lv_obj_t *parent, int first, int last, int value)
{
    char opts[256];
    size_t n = 0;
    for (int v = first; v <= last && n < sizeof(opts); v++)
        n += snprintf(opts + n, sizeof(opts) - n, v == first ? "%02d" : "\n%02d", v);
    lv_obj_t *r = lv_roller_create(parent);
    lv_roller_set_options(r, opts, LV_ROLLER_MODE_NORMAL);
    lv_roller_set_visible_row_count(r, 3);
    lv_roller_set_selected(r, value - first, LV_ANIM_OFF);
    return r;
}

static void add_button(lv_obj_t *parent, const char *text, lv_event_cb_t cb)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, 180, 48);
    lv_obj_t *l = lv_label_create(b);
    lv_label_set_text(l, text);
    lv_obj_center(l);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL);
}

static lv_obj_t *add_row(lv_obj_t *parent)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(row, 12, 0);
    return row;
}

static void time_click_cb(lv_event_t *e)
{
    (void)e;
    struct tm tm;
    if (p.dlg || p.save_ticks || !p.now || !localtime_r(&p.now, &tm)) return;
    hide_keyboard();

    /* Overlay modal en la capa superior: bloquea toques a la pantalla de abajo */
    p.dlg = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(p.dlg);
    lv_obj_set_size(p.dlg, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_color(p.dlg, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(p.dlg, LV_OPA_50, 0);
    lv_obj_add_flag(p.dlg, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *box = lv_obj_create(p.dlg);
    lv_obj_set_size(box, 520, LV_SIZE_CONTENT);
    lv_obj_center(box);
    lv_obj_set_style_bg_color(box, lv_color_hex(0x303030), 0);
    lv_obj_set_style_border_width(box, 0, 0);
    lv_obj_set_style_text_color(box, lv_color_white(), 0);
    lv_obj_set_style_pad_row(box, 16, 0);
    lv_obj_set_flex_flow(box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_label_set_text(lv_label_create(box), T("Fecha y Hora"));

    int year = tm.tm_year + 1900;
    if (year < YEAR_MIN || year > YEAR_MAX) year = YEAR_MIN;

    lv_obj_t *date = add_row(box);          /* dd/mm/aaaa (en ingles, mm/dd) */
    s_roller[R_DAY] = add_roller(date, 1, 31, tm.tm_mday);
    s_roller[R_MONTH] = add_roller(date, 1, 12, tm.tm_mon + 1);
    s_roller[R_YEAR] = add_roller(date, YEAR_MIN, YEAR_MAX, year);
    if (i18n_lang() == LANG_EN) lv_obj_move_to_index(s_roller[R_MONTH], 0);

    lv_obj_t *clock = add_row(box);
    s_roller[R_HOUR] = add_roller(clock, 0, 23, tm.tm_hour);
    lv_label_set_text(lv_label_create(clock), ":");
    s_roller[R_MIN] = add_roller(clock, 0, 59, tm.tm_min);

    lv_obj_t *buttons = add_row(box);
    add_button(buttons, T("Cancelar"), dlg_cancel_cb);
    add_button(buttons, T("Guardar"), dlg_save_cb);
}

static const char *jtext(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsString(v) ? v->valuestring : "";
}

static int jnum(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsNumber(v) ? v->valueint : 0;
}

/* Epoch (s) -> "Fecha y Hora: 27/11/2026 16:59:26" (en inglés, mm/dd), en hora local */
static void show_time(const cJSON *epoch)
{
    if (!cJSON_IsNumber(epoch)) return;
    time_t secs = (time_t)epoch->valuedouble;
    struct tm tm;
    char when[24];
    p.now = secs;
    if (localtime_r(&secs, &tm) && i18n_format_datetime(when, sizeof(when), &tm)) {
        char text[64];
        snprintf(text, sizeof(text), T("Fecha y Hora: %s"), when);
        lv_label_set_text_fmt(objects.gen_time, "%s  " LV_SYMBOL_EDIT, text);
    }
}

/* Bytes -> "124 B", "50.05 KB" o "7.50 MB" */
static void format_bytes(char *out, size_t len, int bytes)
{
    if (bytes >= 1024 * 1024)
        snprintf(out, len, "%.2f MB", bytes / (1024.0 * 1024.0));
    else if (bytes >= 1024)
        snprintf(out, len, "%.2f KB", bytes / 1024.0);
    else
        snprintf(out, len, "%d B", bytes);
}

static void load_general(const cJSON *g)
{
    for (int i = 0; i < F_COUNT; i++)
        lv_textarea_set_text(s_ta[i], jtext(g, FIELDS[i]));
    for (int i = 0; i < S_COUNT; i++) {
        if (cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(g, SWITCHES[i])))
            lv_obj_add_state(s_cb[i], LV_STATE_CHECKED);
        else
            lv_obj_remove_state(s_cb[i], LV_STATE_CHECKED);
    }
    show_time(cJSON_GetObjectItemCaseSensitive(g, "DATE-TIME"));
    char total[24], avail[24];
    format_bytes(total, sizeof(total), jnum(g, "TOTALMEM"));
    format_bytes(avail, sizeof(avail), jnum(g, "FREEMEM"));
    lv_label_set_text_fmt(objects.gen_info, T("Memoria total: %s\nMemoria disponible: %s\nVersión: %s"),
                          total, avail, jtext(g, "VERSION"));
}

void panel_cfg_general_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *g = cJSON_GetObjectItemCaseSensitive(root, "cfgGeneral");
    if (cJSON_IsObject(g) && !p.loaded) {   /* no pisar lo que se está editando */
        p.loaded = cJSON_DetachItemViaPointer(root, g);
        load_general(p.loaded);
        lv_obj_remove_state(objects.gen_save, LV_STATE_DISABLED);
        set_status("");
        if (!p.has_lye) request();          /* sigue getCantLi */
    }

    const cJSON *lye = cJSON_GetObjectItemCaseSensitive(root, "getCantLi");
    if (cJSON_IsObject(lye)) {
        p.has_lye = true;
        lv_label_set_text_fmt(objects.gen_lye, T("%d líneas\n%d entradas"),
                              jnum(lye, "numLines"), jnum(lye, "numInputs"));
    }

    show_time(cJSON_GetObjectItemCaseSensitive(root, "TIEMPO"));   /* respuesta al keepalive */

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        p.save_ticks = 0;
        lv_obj_remove_state(objects.gen_save, LV_STATE_DISABLED);
        if (strcmp(res->valuestring, "OK") == 0) {
            set_status(T("Guardado"));
            if (!p.time_save) {             /* la hora no recarga: no pisar lo escrito */
                cJSON_Delete(p.loaded);     /* releer lo que quedó en la central */
                p.loaded = NULL;
                p.ticks = 0;
                request();
            }
        } else {
            set_status(T("Error al guardar"));
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_general_init(panel_cfg_send_t send, void (*time_set)(time_t))
{
    s_send = send;
    s_time_set = time_set;
    /* La fecha y hora se edita tocandola */
    lv_obj_add_flag(objects.gen_time, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_ext_click_area(objects.gen_time, 12);
    lv_obj_add_event_cb(objects.gen_time, time_click_cb, LV_EVENT_CLICKED, NULL);
    /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
    lv_obj_add_flag(objects.gen_form, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *const ta[F_COUNT] = {
        objects.gen_name, objects.gen_manual, objects.gen_extinguisher,
        objects.gen_location, objects.gen_urlcloud, objects.gen_notes,
    };
    for (int i = 0; i < F_COUNT; i++) {
        s_ta[i] = ta[i];
        lv_obj_add_event_cb(ta[i], ta_cb, LV_EVENT_CLICKED, NULL);
    }
    s_cb[0] = objects.gen_filter;
    s_cb[1] = objects.gen_reles;

    lv_obj_add_event_cb(objects.gen_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.gen_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.general, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.general, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
