/* Logica de la pantalla "Users" (igual a la web /settings: Codigos de acceso).
 * El diseno esta en EEZ Studio; muestra un usuario por vez.
 * La central guarda la lista como JSON en base64. No loguear usuarios ni codigos. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_users.h"
#include "panel_model.h"
#include "screens.h"

#define PERIOD_MS     400
#define LOAD_TIMEOUT  8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT  25     /* periodos sin RESULT -> avisar */
#define FORM_H        416    /* alto de us_form en EEZ */
#define FORM_H_KB     196    /* alto con el teclado visible */

/* La central guarda el base64 en char users[255]: entran 254 caracteres,
 * y el base64 siempre es multiplo de 4 */
#define USR_B64_MAX   252

/* Limites del display (panel_user_t) */
#define NAME_MAX_LEN  (sizeof(((panel_user_t *)0)->username) - 1)
#define CODE_MAX_LEN  (sizeof(((panel_user_t *)0)->code) - 1)

#define LEVEL_ADMIN   2      /* nivel que pide el display para entrar a Config */

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *loaded, *edit;    /* lista recibida y copia editada */
    int idx, ticks, save_ticks;
    bool confirm;            /* falta el segundo toque de Guardar */
    bool showing;            /* cargando widgets: ignorar sus eventos */
} p;

static panel_cfg_send_t s_send;

static void set_status(const char *text)
{
    lv_label_set_text(objects.us_status, text);
}

static void request(void)
{
    s_send("{\"cmdGetData\":\"SSI_GETUSUARIOS\"}");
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

static cJSON *current(void)
{
    return cJSON_GetArrayItem(p.edit, p.idx);
}

static cJSON *new_user(int id, const char *name, int level, const char *code)
{
    cJSON *u = cJSON_CreateObject();
    cJSON_AddNumberToObject(u, "id", id);
    cJSON_AddStringToObject(u, "username", name);
    cJSON_AddNumberToObject(u, "levelAccess", level);
    cJSON_AddStringToObject(u, "code", code);
    return u;
}

/* "USR" (base64) -> arreglo normalizado, con el codigo siempre como texto.
 * "" (central sin usuarios) -> arreglo vacio. NULL si es invalido. */
static cJSON *decode_users(const char *b64)
{
    if (!b64[0]) return cJSON_CreateArray();
    size_t max = strlen(b64);
    unsigned char *buf = malloc(max + 1);
    if (!buf) return NULL;
    int n = panel_b64_decode(b64, buf, max);
    cJSON *raw = n > 0 ? cJSON_ParseWithLength((const char *)buf, n) : NULL;
    free(buf);
    if (!cJSON_IsArray(raw)) {
        cJSON_Delete(raw);
        return NULL;
    }
    cJSON *out = cJSON_CreateArray();
    const cJSON *it;
    cJSON_ArrayForEach(it, raw) {
        const cJSON *c = cJSON_GetObjectItemCaseSensitive(it, "code");
        char num[24] = "";
        if (cJSON_IsNumber(c)) snprintf(num, sizeof(num), "%.0f", c->valuedouble);
        cJSON_AddItemToArray(out, new_user(jnum(it, "id"), jtext(it, "username"),
                                           jnum(it, "levelAccess"),
                                           cJSON_IsString(c) ? c->valuestring : num));
    }
    cJSON_Delete(raw);
    return out;
}

static void b64_encode(const unsigned char *in, size_t len, char *out)
{
    static const char tbl[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (size_t i = 0; i < len; i += 3) {
        uint32_t v = (uint32_t)in[i] << 16;
        if (i + 1 < len) v |= (uint32_t)in[i + 1] << 8;
        if (i + 2 < len) v |= in[i + 2];
        *out++ = tbl[(v >> 18) & 63];
        *out++ = tbl[(v >> 12) & 63];
        *out++ = i + 1 < len ? tbl[(v >> 6) & 63] : '=';
        *out++ = i + 2 < len ? tbl[v & 63] : '=';
    }
    *out = '\0';
}

/* ---- pantalla ------------------------------------------------------------- */

static void set_enabled(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else    lv_obj_add_state(obj, LV_STATE_DISABLED);
}

/* Habilita segun haya datos, usuarios y no se este guardando */
static void update_enabled(void)
{
    bool ready = p.loaded && !p.save_ticks;
    int count = cJSON_GetArraySize(p.edit);
    bool user = ready && count > 0;
    set_enabled(objects.us_save, ready);
    set_enabled(objects.us_add, ready);
    set_enabled(objects.us_del, user && count > 1);
    set_enabled(objects.us_prev, user);
    set_enabled(objects.us_next, user);
    set_enabled(objects.us_name, user);
    set_enabled(objects.us_level, user);
    set_enabled(objects.us_code, user);
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.us_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.us_form, FORM_H);
}

static void show_user(void)
{
    const cJSON *u = current();
    p.showing = true;
    if (u)
        lv_label_set_text_fmt(objects.us_title, "Usuario %d  (%d de %d)",
                              jnum(u, "id"), p.idx + 1, cJSON_GetArraySize(p.edit));
    else
        lv_label_set_text(objects.us_title, p.loaded ? "Sin usuarios" : "-");
    lv_textarea_set_text(objects.us_name, jtext(u, "username"));
    lv_dropdown_set_selected(objects.us_level, jnum(u, "levelAccess") == LEVEL_ADMIN ? 1 : 0);
    lv_textarea_set_text(objects.us_code, jtext(u, "code"));
    p.showing = false;
    update_enabled();
}

static void cancel_confirm(void)
{
    if (p.confirm) {
        p.confirm = false;
        set_status("");
    }
}

static void field_cb(lv_event_t *e)
{
    cJSON *u = current();
    if (!p.timer || p.showing || !u) return;
    lv_obj_t *w = lv_event_get_target(e);
    if (w == objects.us_name)
        cJSON_ReplaceItemInObjectCaseSensitive(u, "username",
            cJSON_CreateString(lv_textarea_get_text(w)));
    else if (w == objects.us_code)
        cJSON_ReplaceItemInObjectCaseSensitive(u, "code",
            cJSON_CreateString(lv_textarea_get_text(w)));
    else if (w == objects.us_level)
        cJSON_ReplaceItemInObjectCaseSensitive(u, "levelAccess",
            cJSON_CreateNumber(lv_dropdown_get_selected(w) + 1));
    cancel_confirm();
}

static void show_code_cb(lv_event_t *e)
{
    (void)e;
    lv_textarea_set_password_mode(objects.us_code,
                                  !lv_obj_has_state(objects.us_show, LV_STATE_CHECKED));
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    if (lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_keyboard_set_mode(objects.us_kb, ta == objects.us_code ? LV_KEYBOARD_MODE_NUMBER
                                                              : LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(objects.us_kb, ta);
    lv_obj_remove_flag(objects.us_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.us_form, FORM_H_KB);
    lv_obj_update_layout(objects.us_form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

static void move_cb(lv_event_t *e)
{
    int count = cJSON_GetArraySize(p.edit);
    if (!count) return;
    p.idx = (p.idx + (int)(intptr_t)lv_event_get_user_data(e) + count) % count;
    hide_keyboard();
    show_user();
}

static void add_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded || p.save_ticks) return;
    if (cJSON_GetArraySize(p.edit) >= PANEL_MAX_USERS) {
        set_status("No entran mas usuarios");
        return;
    }
    int id = 0;
    const cJSON *u;
    cJSON_ArrayForEach(u, p.edit)
        if (jnum(u, "id") > id) id = jnum(u, "id");
    cJSON_AddItemToArray(p.edit, new_user(id + 1, "", 1, ""));
    p.idx = cJSON_GetArraySize(p.edit) - 1;
    cancel_confirm();
    set_status("Completar nombre y codigo");
    hide_keyboard();
    show_user();
}

static void del_cb(lv_event_t *e)
{
    (void)e;
    int count = cJSON_GetArraySize(p.edit);
    if (!p.loaded || p.save_ticks || count <= 1) return;
    cJSON_DeleteItemFromArray(p.edit, p.idx);
    if (p.idx >= count - 1) p.idx = count - 2;
    cancel_confirm();
    set_status("Eliminado (falta Guardar)");
    hide_keyboard();
    show_user();
}

/* ---- guardar -------------------------------------------------------------- */

/* NULL si la lista es valida; si no, deja p.idx en el usuario con el problema */
static const char *validate(void)
{
    bool admin = false;
    for (int i = 0; i < cJSON_GetArraySize(p.edit); i++) {
        const cJSON *u = cJSON_GetArrayItem(p.edit, i);
        const char *name = jtext(u, "username"), *code = jtext(u, "code");
        const char *error = NULL;
        if (!name[0] || !code[0])               error = "Falta nombre o codigo";
        else if (strlen(name) > NAME_MAX_LEN)   error = "Nombre demasiado largo";
        else if (strlen(code) > CODE_MAX_LEN ||
                 strspn(code, "0123456789") != strlen(code))
            error = "Codigo: solo numeros, hasta 11";
        if (error) {
            p.idx = i;
            return error;
        }
        if (jnum(u, "levelAccess") == LEVEL_ADMIN) admin = true;
    }
    return admin ? NULL : "Falta un usuario nivel 2";
}

static void save_failed(const char *why)
{
    p.save_ticks = 0;
    update_enabled();
    set_status(why);
}

/* {"cmdSetData":{"cfgUsers":{"USR":"<base64>"}}}; false si no entra en la central */
static bool build_msg(char *msg, size_t size)
{
    char *json = cJSON_PrintUnformatted(p.edit);
    if (!json) return false;
    size_t len = strlen(json);
    bool fits = (len + 2) / 3 * 4 <= USR_B64_MAX;
    if (fits) {
        char b64[USR_B64_MAX + 1];
        b64_encode((const unsigned char *)json, len, b64);
        snprintf(msg, size, "{\"cmdSetData\":{\"cfgUsers\":{\"USR\":\"%s\"}}}", b64);
    }
    cJSON_free(json);
    return fits;
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.loaded || p.save_ticks) return;
    hide_keyboard();

    if (cJSON_Compare(p.loaded, p.edit, true)) {
        set_status("Sin cambios");
        return;
    }
    const char *error = validate();
    if (error) {
        p.confirm = false;
        show_user();
        set_status(error);
        return;
    }
    char msg[USR_B64_MAX + 64];
    if (!build_msg(msg, sizeof(msg))) {
        set_status("Lista muy larga: acortar o eliminar");
    } else if (!p.confirm) {
        p.confirm = true;           /* guardar reinicia la central */
        set_status("Reinicia la central: tocar Guardar otra vez");
    } else {
        p.confirm = false;
        if (s_send(msg)) {
            p.save_ticks = SAVE_TIMEOUT;
            update_enabled();
            set_status("Guardando...");
        } else {
            set_status("Error al enviar");
        }
    }
}

/* ---- ciclo de vida -------------------------------------------------------- */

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
    memset(&p, 0, sizeof(p));
    p.showing = true;               /* no dejar codigos en los widgets */
    lv_textarea_set_text(objects.us_name, "");
    lv_textarea_set_text(objects.us_code, "");
    p.showing = false;
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    lv_obj_remove_state(objects.us_show, LV_STATE_CHECKED);
    lv_textarea_set_password_mode(objects.us_code, true);
    show_user();
    hide_keyboard();
    lv_obj_scroll_to_y(objects.us_form, 0, LV_ANIM_OFF);
    set_status("Cargando...");
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

void panel_cfg_users_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    const cJSON *usr = cJSON_GetObjectItemCaseSensitive(root, "USR");
    if (cJSON_IsString(usr) && !p.loaded) {     /* no pisar lo que se edita */
        p.loaded = decode_users(usr->valuestring);
        if (p.loaded) {
            p.edit = cJSON_Duplicate(p.loaded, true);
            if (p.idx >= cJSON_GetArraySize(p.edit)) p.idx = 0;
            show_user();
            set_status("");
        } else {
            set_status("Lista de usuarios invalida");
        }
    }

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        if (strcmp(res->valuestring, "OK") != 0) {
            save_failed("Error al guardar");
        } else {
            p.save_ticks = 0;
            set_status("Guardado");
            drop_data();            /* releer lo que quedo en la central */
            update_enabled();
            p.ticks = 0;
            request();
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_users_init(panel_cfg_send_t send)
{
    s_send = send;

    /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
    lv_obj_add_flag(objects.us_form, LV_OBJ_FLAG_CLICKABLE);

    lv_textarea_set_max_length(objects.us_name, NAME_MAX_LEN);
    lv_textarea_set_max_length(objects.us_code, CODE_MAX_LEN);
    lv_textarea_set_accepted_chars(objects.us_code, "0123456789");

    lv_obj_t *const fields[] = { objects.us_name, objects.us_level, objects.us_code };
    for (int i = 0; i < 3; i++)
        lv_obj_add_event_cb(fields[i], field_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(objects.us_name, ta_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.us_code, ta_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.us_show, show_code_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_add_event_cb(objects.us_prev, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    lv_obj_add_event_cb(objects.us_next, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
    lv_obj_add_event_cb(objects.us_add, add_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.us_del, del_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.us_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.us_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.users, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.users, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
