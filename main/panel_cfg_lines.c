/* Logica de la pantalla "Lines" (igual a la web /settings/lines).
 * El diseno esta en EEZ Studio; muestra una linea por vez. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_lines.h"
#include "screens.h"

#define PERIOD_MS     400
#define LOAD_TIMEOUT  8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT  25     /* periodos sin RESULT -> avisar */
#define MAX_PAYLOAD   2048
#define FORM_H        416    /* alto de ln_form en EEZ */
#define FORM_H_KB     196    /* alto con el teclado visible */

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *loaded, *edit;    /* cfgLines recibido y copia editada */
    bool filter_loaded;
    int idx;
    int ticks, save_ticks;   /* save_ticks > 0: esperando RESULT */
    char *next_msg;          /* cfgLines pendiente: va despues del filtro */
    bool confirm;            /* falta el segundo toque de Guardar */
} p;

static panel_cfg_send_t s_send;

static void set_status(const char *text)
{
    lv_label_set_text(objects.ln_status, text);
}

static void request(void)
{
    s_send("{\"cmdGetData\":\"SSI_CONFIGLINEAS\"}");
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

static const char *cam_url(const cJSON *line)
{
    return jtext(cJSON_GetObjectItemCaseSensitive(line, "cam"), "url");
}

static void set_checked(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_add_state(obj, LV_STATE_CHECKED);
    else    lv_obj_remove_state(obj, LV_STATE_CHECKED);
}

static void set_enabled(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else    lv_obj_add_state(obj, LV_STATE_DISABLED);
}

/* Habilita o bloquea todo lo editable (sin datos o guardando) */
static void set_editable(bool on)
{
    lv_obj_t *const w[] = {
        objects.ln_save, objects.ln_filter, objects.ln_prev, objects.ln_next,
        objects.ln_enable, objects.ln_mode, objects.ln_alias, objects.ln_url,
    };
    for (size_t i = 0; i < sizeof(w) / sizeof(w[0]); i++) set_enabled(w[i], on);
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.ln_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.ln_form, FORM_H);
}

/* La central arma su JSON sin escapar: comillas, \ y saltos de linea lo rompen */
static void add_clean(cJSON *obj, const char *key, const char *src)
{
    char *s = strdup(src);
    if (!s) return;
    for (char *c = s; *c; c++) {
        if (*c == '"') *c = '\'';
        else if (*c == '\\') *c = '/';
        else if ((unsigned char)*c < 0x20) *c = ' ';
    }
    cJSON_AddStringToObject(obj, key, s);
    free(s);
}

/* Widgets -> copia editada */
static void store_line(void)
{
    cJSON *line = cJSON_GetArrayItem(p.edit, p.idx);
    if (!line) return;
    cJSON *n = cJSON_CreateObject();
    cJSON_AddNumberToObject(n, "number", jnum(line, "number"));
    cJSON_AddNumberToObject(n, "enable", lv_obj_has_state(objects.ln_enable, LV_STATE_CHECKED));
    cJSON_AddNumberToObject(n, "modo", lv_obj_has_state(objects.ln_mode, LV_STATE_CHECKED));
    cJSON_AddStringToObject(n, "alias", lv_textarea_get_text(objects.ln_alias));
    cJSON *cam = cJSON_AddObjectToObject(n, "cam");
    cJSON_AddStringToObject(cam, "url", lv_textarea_get_text(objects.ln_url));
    cJSON_ReplaceItemInArray(p.edit, p.idx, n);
}

/* Copia editada -> widgets */
static void show_line(void)
{
    const cJSON *line = cJSON_GetArrayItem(p.edit, p.idx);
    lv_label_set_text_fmt(objects.ln_title, "Linea %d  (%d de %d)",
                          jnum(line, "number"), p.idx + 1, cJSON_GetArraySize(p.edit));
    set_checked(objects.ln_enable, jnum(line, "enable") == 1);
    set_checked(objects.ln_mode, jnum(line, "modo") == 1);
    lv_textarea_set_text(objects.ln_alias, jtext(line, "alias"));
    lv_textarea_set_text(objects.ln_url, cam_url(line));
}

static void move_cb(lv_event_t *e)
{
    int count = cJSON_GetArraySize(p.edit);
    if (!count) return;
    store_line();
    p.idx = (p.idx + (int)(intptr_t)lv_event_get_user_data(e) + count) % count;
    hide_keyboard();
    show_line();
}

/* {"cmdSetData":{"cfgLines":[...]}} con las lineas y campos cambiados; NULL si no hay cambios */
static char *build_lines_msg(void)
{
    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON *arr = cJSON_AddArrayToObject(set, "cfgLines");
    for (int i = 0; i < cJSON_GetArraySize(p.edit); i++) {
        const cJSON *old = cJSON_GetArrayItem(p.loaded, i);
        const cJSON *now = cJSON_GetArrayItem(p.edit, i);
        cJSON *d = cJSON_CreateObject();
        cJSON_AddNumberToObject(d, "number", jnum(now, "number"));
        if ((jnum(old, "enable") == 1) != (jnum(now, "enable") == 1))
            cJSON_AddNumberToObject(d, "enable", jnum(now, "enable"));
        if ((jnum(old, "modo") == 1) != (jnum(now, "modo") == 1))
            cJSON_AddNumberToObject(d, "modo", jnum(now, "modo"));
        if (strcmp(jtext(old, "alias"), jtext(now, "alias")) != 0)
            add_clean(d, "alias", jtext(now, "alias"));
        if (strcmp(cam_url(old), cam_url(now)) != 0)
            add_clean(cJSON_AddObjectToObject(d, "cam"), "url", cam_url(now));
        if (cJSON_GetArraySize(d) > 1) cJSON_AddItemToArray(arr, d);
        else cJSON_Delete(d);
    }
    char *txt = cJSON_GetArraySize(arr) ? cJSON_PrintUnformatted(msg) : NULL;
    cJSON_Delete(msg);
    return txt;
}

static void save_failed(const char *why)
{
    p.save_ticks = 0;
    cJSON_free(p.next_msg);
    p.next_msg = NULL;
    set_editable(true);
    set_status(why);
}

static void send_save(const char *msg)
{
    if (s_send(msg)) p.save_ticks = SAVE_TIMEOUT;
    else save_failed("Error al enviar");
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded || p.save_ticks) return;
    hide_keyboard();
    store_line();

    char *lines = build_lines_msg();
    bool filter = lv_obj_has_state(objects.ln_filter, LV_STATE_CHECKED);
    bool filter_changed = filter != p.filter_loaded;

    if (!lines && !filter_changed) {
        set_status("Sin cambios");
    } else if (lines && strlen(lines) > MAX_PAYLOAD) {
        set_status("Demasiados cambios: guardar por partes");
    } else if (lines && !p.confirm) {
        p.confirm = true;           /* guardar lineas reinicia la central */
        set_status("Reinicia la central: tocar Guardar otra vez");
    } else {
        p.confirm = false;
        set_editable(false);
        set_status("Guardando...");
        if (filter_changed) {       /* primero el filtro (cfgGeneral), como la web */
            p.next_msg = lines;
            lines = NULL;
            send_save(filter ? "{\"cmdSetData\":{\"cfgGeneral\":{\"FILTER-ANLINES\":true}}}"
                             : "{\"cmdSetData\":{\"cfgGeneral\":{\"FILTER-ANLINES\":false}}}");
        } else {
            send_save(lines);
        }
    }
    cJSON_free(lines);
}

/* Cualquier cambio anula la confirmacion pendiente */
static void edited_cb(lv_event_t *e)
{
    (void)e;
    if (p.confirm) {
        p.confirm = false;
        set_status("");
    }
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    if (lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_keyboard_set_textarea(objects.ln_kb, ta);
    lv_obj_remove_flag(objects.ln_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.ln_form, FORM_H_KB);
    lv_obj_update_layout(objects.ln_form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

static void drop_data(void)
{
    cJSON_Delete(p.loaded);
    cJSON_Delete(p.edit);
    p.loaded = p.edit = NULL;
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    if (p.save_ticks && --p.save_ticks == 0) save_failed("Sin respuesta al guardar");
    if (++p.ticks % LOAD_TIMEOUT == 0 && !p.loaded) {
        set_status("Sin datos de la central, reintentando...");
        request();
    }
}

/* Al salir de la pantalla (los cambios sin guardar se descartan) */
static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.timer) return;
    lv_timer_delete(p.timer);
    drop_data();
    cJSON_free(p.next_msg);
    memset(&p, 0, sizeof(p));
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    set_checked(objects.ln_filter, false);
    set_checked(objects.ln_enable, false);
    set_checked(objects.ln_mode, false);
    lv_textarea_set_text(objects.ln_alias, "");
    lv_textarea_set_text(objects.ln_url, "");
    lv_label_set_text(objects.ln_title, "Linea -");
    set_editable(false);
    hide_keyboard();
    lv_obj_scroll_to_y(objects.ln_form, 0, LV_ANIM_OFF);
    set_status("Cargando...");
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

void panel_cfg_lines_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *arr = cJSON_GetObjectItemCaseSensitive(root, "cfgLines");
    if (cJSON_IsArray(arr) && cJSON_GetArraySize(arr) > 0 && !p.loaded) {
        p.filter_loaded = cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(root, "FILTER_ANLINES"));
        p.loaded = cJSON_DetachItemViaPointer(root, arr);
        p.edit = cJSON_Duplicate(p.loaded, true);
        if (p.idx >= cJSON_GetArraySize(p.edit)) p.idx = 0;
        set_checked(objects.ln_filter, p.filter_loaded);
        show_line();
        set_editable(true);
        set_status("");
    }

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        if (strcmp(res->valuestring, "OK") != 0) {
            save_failed("Error al guardar");
        } else if (p.next_msg) {
            char *msg = p.next_msg;
            p.next_msg = NULL;
            send_save(msg);
            cJSON_free(msg);
        } else {
            p.save_ticks = 0;
            set_status("Guardado");
            drop_data();            /* releer lo que quedo en la central */
            set_editable(false);
            p.ticks = 0;
            request();
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_lines_init(panel_cfg_send_t send)
{
    s_send = send;

    /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
    lv_obj_add_flag(objects.ln_form, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *const ta[] = { objects.ln_alias, objects.ln_url };
    for (int i = 0; i < 2; i++) {
        lv_obj_add_event_cb(ta[i], ta_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(ta[i], edited_cb, LV_EVENT_CLICKED, NULL);
    }
    lv_obj_t *const checks[] = { objects.ln_filter, objects.ln_enable, objects.ln_mode };
    for (int i = 0; i < 3; i++)
        lv_obj_add_event_cb(checks[i], edited_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_add_event_cb(objects.ln_prev, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    lv_obj_add_event_cb(objects.ln_next, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
    lv_obj_add_event_cb(objects.ln_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.ln_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.lines, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.lines, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
