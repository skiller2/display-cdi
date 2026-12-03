/* Logica de la pantalla "General" (igual a la web /settings/general).
 * El diseno esta en EEZ Studio (pantalla General); aca solo carga y guardado. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    int ticks, save_ticks;   /* save_ticks > 0: esperando RESULT */
} p;

static panel_cfg_send_t s_send;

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
            p.save_ticks = SAVE_TIMEOUT;
            lv_obj_add_state(objects.gen_save, LV_STATE_DISABLED);
        } else {
            set_status(T("Error al enviar"));
        }
        cJSON_free(txt);
    }
    cJSON_Delete(msg);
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

/* "2026-11-27T16:59:26-03:00" -> "Fecha y Hora: 27/11/2026 16:59:26" (en inglés, mm/dd) */
static void show_time(const char *iso)
{
    struct tm tm = { 0 };
    char when[24];
    if (sscanf(iso, "%d-%d-%dT%d:%d:%d", &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
               &tm.tm_hour, &tm.tm_min, &tm.tm_sec) == 6) {
        tm.tm_year -= 1900;
        tm.tm_mon -= 1;
        if (i18n_format_datetime(when, sizeof(when), &tm))
            lv_label_set_text_fmt(objects.gen_time, T("Fecha y Hora: %s"), when);
    }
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
    show_time(jtext(g, "TIEMPO"));
    lv_label_set_text_fmt(objects.gen_info, T("Memoria total: %d\nMemoria disponible: %d\nVersión: %s"),
                          jnum(g, "TOTALMEM"), jnum(g, "FREEMEM"), jtext(g, "VERSION"));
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

    show_time(jtext(root, "TIEMPO"));       /* respuesta al keepalive */

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        p.save_ticks = 0;
        lv_obj_remove_state(objects.gen_save, LV_STATE_DISABLED);
        if (strcmp(res->valuestring, "OK") == 0) {
            set_status(T("Guardado"));
            cJSON_Delete(p.loaded);         /* releer lo que quedó en la central */
            p.loaded = NULL;
            p.ticks = 0;
            request();
        } else {
            set_status(T("Error al guardar"));
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_general_init(panel_cfg_send_t send)
{
    s_send = send;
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
