/* Logica de la pantalla "Telegram" (igual a la web /settings/telegram).
 * El diseno esta en EEZ Studio. No loguear token ni chat ID. */
#include <stdio.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_telegram.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS     400
#define LOAD_TIMEOUT  8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT  25     /* periodos sin RESULT -> avisar */
#define FIELD_MAX_LEN 49     /* la central usa char token[50] y chatid[50] */
#define FORM_H        416    /* alto de tg_form en EEZ */
#define FORM_H_KB     196    /* alto con el teclado visible */

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *loaded;           /* cfgTelegram recibido: se envia solo lo que cambio */
    int ticks, save_ticks;   /* save_ticks > 0: esperando RESULT */
} p;

static panel_cfg_send_t s_send;

static void set_status(const char *text)
{
    lv_label_set_text(objects.tg_status, text);
}

static void request(void)
{
    s_send("{\"cmdGetData\":\"SSI_GETTELEGRAM\"}");
}

static const char *jtext(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsString(v) ? v->valuestring : "";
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
        objects.tg_save, objects.tg_enable, objects.tg_token, objects.tg_chat,
    };
    for (size_t i = 0; i < sizeof(w) / sizeof(w[0]); i++) set_enabled(w[i], on);
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.tg_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.tg_form, FORM_H);
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    if (lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_keyboard_set_textarea(objects.tg_kb, ta);
    lv_obj_remove_flag(objects.tg_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.tg_form, FORM_H_KB);
    lv_obj_update_layout(objects.tg_form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

static void show_token_cb(lv_event_t *e)
{
    (void)e;
    lv_textarea_set_password_mode(objects.tg_token,
                                  !lv_obj_has_state(objects.tg_show, LV_STATE_CHECKED));
}

/* Agrega el campo si cambio. La central arma su JSON sin escapar:
 * comillas, \ y caracteres de control lo rompen */
static void add_if_changed(cJSON *cfg, const char *key, lv_obj_t *ta)
{
    const char *now = lv_textarea_get_text(ta);
    if (strcmp(jtext(p.loaded, key), now) == 0) return;
    cJSON *v = cJSON_AddStringToObject(cfg, key, now);
    if (!v) return;
    for (char *c = v->valuestring; *c; c++) {
        if (*c == '"') *c = '\'';
        else if (*c == '\\') *c = '/';
        else if ((unsigned char)*c < 0x20) *c = ' ';
    }
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded || p.save_ticks) return;
    hide_keyboard();

    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON *cfg = cJSON_AddObjectToObject(set, "cfgTelegram");
    bool enable = lv_obj_has_state(objects.tg_enable, LV_STATE_CHECKED);
    if (enable != cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p.loaded, "enable")))
        cJSON_AddBoolToObject(cfg, "enable", enable);
    add_if_changed(cfg, "token", objects.tg_token);
    add_if_changed(cfg, "chatID", objects.tg_chat);

    if (!cfg->child) {
        set_status(T("Sin cambios"));
    } else {
        char *txt = cJSON_PrintUnformatted(msg);
        if (txt && s_send(txt)) {
            p.save_ticks = SAVE_TIMEOUT;
            set_editable(false);
            set_status(T("Guardando..."));
        } else {
            set_status(T("Error al enviar"));
        }
        cJSON_free(txt);
    }
    cJSON_Delete(msg);
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    if (p.save_ticks && --p.save_ticks == 0) {
        set_editable(true);
        set_status(T("Sin respuesta al guardar"));
    }
    if (++p.ticks % LOAD_TIMEOUT == 0 && !p.loaded) {
        set_status(T("Sin datos de la central, reintentando..."));
        request();
    }
}

static void clear_widgets(void)
{
    lv_textarea_set_text(objects.tg_token, "");
    lv_textarea_set_text(objects.tg_chat, "");
    lv_obj_remove_state(objects.tg_enable, LV_STATE_CHECKED);
}

/* Al salir de la pantalla (los cambios sin guardar se descartan) */
static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.timer) return;
    lv_timer_delete(p.timer);
    cJSON_Delete(p.loaded);
    memset(&p, 0, sizeof(p));
    clear_widgets();                /* no dejar el token en pantalla */
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    clear_widgets();
    lv_obj_remove_state(objects.tg_show, LV_STATE_CHECKED);
    lv_textarea_set_password_mode(objects.tg_token, true);
    set_editable(false);
    hide_keyboard();
    lv_obj_scroll_to_y(objects.tg_form, 0, LV_ANIM_OFF);
    set_status(T("Cargando..."));
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

void panel_cfg_telegram_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *tg = cJSON_GetObjectItemCaseSensitive(root, "cfgTelegram");
    if (cJSON_IsObject(tg) && !p.loaded) {      /* no pisar lo que se edita */
        p.loaded = cJSON_DetachItemViaPointer(root, tg);
        if (cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p.loaded, "enable")))
            lv_obj_add_state(objects.tg_enable, LV_STATE_CHECKED);
        lv_textarea_set_text(objects.tg_token, jtext(p.loaded, "token"));
        lv_textarea_set_text(objects.tg_chat, jtext(p.loaded, "chatID"));
        set_editable(true);
        set_status("");
    }

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        p.save_ticks = 0;
        if (strcmp(res->valuestring, "OK") != 0) {
            set_editable(true);
            set_status(T("Error al guardar"));
        } else {
            set_status(T("Guardado"));
            cJSON_Delete(p.loaded);             /* releer lo que quedo en la central */
            p.loaded = NULL;
            clear_widgets();
            set_editable(false);
            p.ticks = 0;
            request();
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_telegram_init(panel_cfg_send_t send)
{
    s_send = send;

    /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
    lv_obj_add_flag(objects.tg_form, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *const ta[] = { objects.tg_token, objects.tg_chat };
    for (int i = 0; i < 2; i++) {
        lv_textarea_set_max_length(ta[i], FIELD_MAX_LEN);
        lv_obj_add_event_cb(ta[i], ta_cb, LV_EVENT_CLICKED, NULL);
    }
    lv_obj_add_event_cb(objects.tg_show, show_token_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(objects.tg_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.tg_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.telegram, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.telegram, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
