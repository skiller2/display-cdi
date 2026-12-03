/* Logica de la pantalla "Network": red de la CENTRAL (web /settings/network).
 * El WiFi del propio display es la pantalla "Wifi". Diseno en EEZ Studio.
 * No loguear claves. */
#include <stdio.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_network.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS      400
#define LOAD_TIMEOUT   8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT   25     /* periodos sin RESULT -> avisar */
#define FORM_H         416    /* alto de nw_form en EEZ */
#define FORM_H_KB      196    /* alto con el teclado visible */
#define SSID_MAX_LEN   32     /* limite WiFi */
#define PASS_MAX_LEN   49     /* la central usa char pass[50] */
#define WPA2_MIN_LEN   9      /* con menos, la central deja el AP abierto */
#define SUFFIX_LEN     7      /* "-XXXXXX" que la central agrega al SSID del AP */
#define AUTH_OPEN      0      /* valores AUTH_AP de la central */
#define AUTH_WPA2      3

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

enum { F_STA_SSID, F_STA_PASS, F_AP_SSID, F_AP_PASS, F_COUNT };

static const char *const KEYS[F_COUNT] = { "SSID_STA", "PASS_STA", "SSID_AP", "PASS_AP" };
static const int MAX_LEN[F_COUNT] = { SSID_MAX_LEN, PASS_MAX_LEN, SSID_MAX_LEN, PASS_MAX_LEN };

static lv_obj_t *s_ta[F_COUNT];   /* widgets de EEZ */

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *loaded;           /* cfgWifi recibido: se envia solo lo que cambio */
    int auth_sel;            /* seleccion de seguridad al cargar */
    int ticks, save_ticks;   /* save_ticks > 0: esperando RESULT */
} p;

static panel_cfg_send_t s_send;

static void set_status(const char *text)
{
    lv_label_set_text(objects.nw_status, text);
}

static void request(void)
{
    s_send("{\"cmdGetData\":\"SSI_CONFIGWIFI\"}");
}

static const char *loaded_text(int field)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(p.loaded, KEYS[field]);
    return cJSON_IsString(v) ? v->valuestring : "";
}

static const char *now_text(int field)
{
    return lv_textarea_get_text(s_ta[field]);
}

static bool changed(int field)
{
    return strcmp(loaded_text(field), now_text(field)) != 0;
}

static void set_enabled(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else    lv_obj_add_state(obj, LV_STATE_DISABLED);
}

/* Habilita o bloquea todo lo editable (sin datos o guardando) */
static void set_editable(bool on)
{
    lv_obj_t *const w[] = { objects.nw_save, objects.nw_ap_enable, objects.nw_ap_auth };
    for (size_t i = 0; i < COUNT_OF(w); i++) set_enabled(w[i], on);
    for (int i = 0; i < F_COUNT; i++) set_enabled(s_ta[i], on);
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.nw_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.nw_form, FORM_H);
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    if (lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_keyboard_set_textarea(objects.nw_kb, ta);
    lv_obj_remove_flag(objects.nw_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.nw_form, FORM_H_KB);
    lv_obj_update_layout(objects.nw_form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

static void hide_passwords(bool hide)
{
    lv_textarea_set_password_mode(s_ta[F_STA_PASS], hide);
    lv_textarea_set_password_mode(s_ta[F_AP_PASS], hide);
}

static void show_cb(lv_event_t *e)
{
    (void)e;
    hide_passwords(!lv_obj_has_state(objects.nw_show, LV_STATE_CHECKED));
}

/* ---- guardar -------------------------------------------------------------- */

/* La central arma su JSON sin escapar y usa el texto como formato de snprintf:
 * comillas, \ y % romperian el valor. En claves no se puede reemplazar. */
static bool has_bad_chars(const char *s)
{
    for (; *s; s++)
        if (*s == '"' || *s == '\\' || *s == '%' || (unsigned char)*s < 0x20) return true;
    return false;
}

/* El SSID del AP termina en "-XXXXXX": largo que tendra en la central */
static size_t ap_ssid_final_len(const char *ssid)
{
    const char *old = loaded_text(F_AP_SSID);
    size_t old_len = strlen(old), len = strlen(ssid);
    if (old_len >= SUFFIX_LEN && strstr(ssid, old + old_len - SUFFIX_LEN) &&
        old[old_len - SUFFIX_LEN] == '-')
        return len;
    return len + SUFFIX_LEN;
}

/* NULL si lo modificado es valido */
static const char *validate(bool security_changed)
{
    for (int i = 0; i < F_COUNT; i++) {
        if (!changed(i)) continue;
        if (has_bad_chars(now_text(i))) return T("No usar comillas, \\ ni %");
        if (strlen(now_text(i)) > (size_t)MAX_LEN[i]) return T("Texto demasiado largo");
    }
    if ((changed(F_STA_SSID) && !now_text(F_STA_SSID)[0]) ||
        (changed(F_AP_SSID) && !now_text(F_AP_SSID)[0]))
        return T("El SSID no puede quedar vacío");
    if (changed(F_AP_SSID) && ap_ssid_final_len(now_text(F_AP_SSID)) > SSID_MAX_LEN)
        return T("SSID del AP muy largo (máx. 25 + sufijo)");
    if (security_changed && lv_dropdown_get_selected(objects.nw_ap_auth) == 1 &&
        strlen(now_text(F_AP_PASS)) < WPA2_MIN_LEN)
        return T("WPA2: clave del AP de 9 o más");
    return NULL;
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded || p.save_ticks) return;
    hide_keyboard();

    int sel = (int)lv_dropdown_get_selected(objects.nw_ap_auth);
    int auth = cJSON_GetNumberValue(cJSON_GetObjectItemCaseSensitive(p.loaded, "AUTH_AP"));
    bool auth_changed = sel != p.auth_sel;
    bool security_changed = auth_changed || changed(F_AP_PASS);

    const char *error = validate(security_changed);
    if (error) {
        set_status(error);
        return;
    }

    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON *cfg = cJSON_AddObjectToObject(set, "cfgWifi");

    for (int i = 0; i < F_AP_PASS; i++)
        if (changed(i)) cJSON_AddStringToObject(cfg, KEYS[i], now_text(i));
    bool enable = lv_obj_has_state(objects.nw_ap_enable, LV_STATE_CHECKED);
    if (enable != cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p.loaded, "ENABLE_AP")))
        cJSON_AddBoolToObject(cfg, "ENABLE_AP", enable);

    /* La central valida el largo de la clave al recibir AUTH_AP: van juntas,
     * la clave primero. Un modo desconocido no se pisa si no se toca. */
    if (security_changed) {
        cJSON_AddStringToObject(cfg, KEYS[F_AP_PASS], now_text(F_AP_PASS));
        if (auth_changed || auth == AUTH_OPEN || auth == AUTH_WPA2)
            cJSON_AddNumberToObject(cfg, "AUTH_AP", sel == 1 ? AUTH_WPA2 : AUTH_OPEN);
    }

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

/* ---- ciclo de vida -------------------------------------------------------- */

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
    for (int i = 0; i < F_COUNT; i++) lv_textarea_set_text(s_ta[i], "");
    lv_obj_remove_state(objects.nw_ap_enable, LV_STATE_CHECKED);
    lv_dropdown_set_selected(objects.nw_ap_auth, 0);
}

/* Al salir de la pantalla (los cambios sin guardar se descartan) */
static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.timer) return;
    lv_timer_delete(p.timer);
    cJSON_Delete(p.loaded);
    memset(&p, 0, sizeof(p));
    clear_widgets();                /* no dejar claves en pantalla */
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    clear_widgets();
    lv_obj_remove_state(objects.nw_show, LV_STATE_CHECKED);
    hide_passwords(true);
    set_editable(false);
    hide_keyboard();
    lv_obj_scroll_to_y(objects.nw_form, 0, LV_ANIM_OFF);
    set_status(T("Cargando..."));
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

static void load_widgets(void)
{
    for (int i = 0; i < F_COUNT; i++) lv_textarea_set_text(s_ta[i], loaded_text(i));
    if (cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(p.loaded, "ENABLE_AP")))
        lv_obj_add_state(objects.nw_ap_enable, LV_STATE_CHECKED);
    const cJSON *auth = cJSON_GetObjectItemCaseSensitive(p.loaded, "AUTH_AP");
    p.auth_sel = cJSON_IsNumber(auth) && auth->valueint != AUTH_OPEN ? 1 : 0;
    lv_dropdown_set_selected(objects.nw_ap_auth, p.auth_sel);
}

void panel_cfg_network_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *wifi = cJSON_GetObjectItemCaseSensitive(root, "cfgWifi");
    if (cJSON_IsObject(wifi) && !p.loaded) {    /* no pisar lo que se edita */
        p.loaded = cJSON_DetachItemViaPointer(root, wifi);
        load_widgets();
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

void panel_cfg_network_init(panel_cfg_send_t send)
{
    s_send = send;
    s_ta[F_STA_SSID] = objects.nw_sta_ssid;
    s_ta[F_STA_PASS] = objects.nw_sta_pass;
    s_ta[F_AP_SSID]  = objects.nw_ap_ssid;
    s_ta[F_AP_PASS]  = objects.nw_ap_pass;

    /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
    lv_obj_add_flag(objects.nw_form, LV_OBJ_FLAG_CLICKABLE);

    for (int i = 0; i < F_COUNT; i++) {
        lv_textarea_set_max_length(s_ta[i], MAX_LEN[i]);
        lv_obj_add_event_cb(s_ta[i], ta_cb, LV_EVENT_CLICKED, NULL);
    }
    lv_obj_add_event_cb(objects.nw_show, show_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(objects.nw_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.nw_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.network, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.network, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
