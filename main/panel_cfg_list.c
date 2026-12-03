/* Pantallas de configuracion "lista de registros": Entradas, Zonas de robo y
 * Timers de salidas (igual a la web). El diseno esta en EEZ Studio y muestra un
 * registro por vez; aca un motor comun hace carga, edicion y guardado. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_list.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS      400
#define LOAD_TIMEOUT   8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT   25     /* periodos sin RESULT -> avisar */
#define MAX_PAYLOAD    2048
#define MAX_FIELDS     8
#define FORM_H         416    /* alto de *_form en EEZ */
#define FORM_H_KB      196    /* alto con el teclado visible */
#define NUM_MAX_LEN    6
#define INPUT_ROBO     19     /* tipo de entrada que usa zona */
#define INPUTS_PER_MOD 7
#define OUTPUTS_PER_MOD 3

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

typedef enum {
    F_FLAG,     /* casilla, numero 0/1 */
    F_BOOL,     /* casilla, true/false */
    F_TEXT,
    F_UINT,     /* numero >= 0 escrito en un campo de texto */
    F_LIST,     /* lista desplegable -> values[seleccion] */
} ftype_t;

typedef struct {
    lv_obj_t **w;
    ftype_t type;
    const char *key, *sub;      /* sub: clave dentro del objeto "key" */
    const int *values;
    int n_values;
} field_t;

typedef struct list_screen {
    const char *ssi, *array;    /* pedido y nombre del arreglo (GET y POST) */
    const field_t *fields;
    int n_fields;
    lv_obj_t **screen, **status, **save, **form, **title, **prev, **next, **kb;
    void (*show_title)(const cJSON *rec);
    void (*refresh)(const cJSON *rec);   /* habilitar / ocultar segun valores */
    void (*changed)(cJSON *rec, const field_t *f);
} list_screen_t;

static struct {
    const list_screen_t *s;     /* != NULL: pantalla abierta */
    lv_timer_t *timer;
    cJSON *loaded, *edit;
    int idx, ticks, save_ticks;
    bool showing;               /* cargando widgets: ignorar sus eventos */
} p;

static panel_cfg_send_t s_send;

/* ---- utilidades ---------------------------------------------------------- */

static int jnum(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsNumber(v) ? v->valueint : cJSON_IsTrue(v);
}

static const cJSON *jfield(const cJSON *rec, const field_t *f)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(rec, f->key);
    return f->sub ? cJSON_GetObjectItemCaseSensitive(v, f->sub) : v;
}

/* Reemplaza (o agrega) el valor de un campo; toma posesion de "value" */
static void jset(cJSON *rec, const field_t *f, cJSON *value)
{
    const char *key = f->key;
    if (f->sub) {
        cJSON *obj = cJSON_GetObjectItemCaseSensitive(rec, f->key);
        if (!cJSON_IsObject(obj)) {
            cJSON_DeleteItemFromObjectCaseSensitive(rec, f->key);
            obj = cJSON_AddObjectToObject(rec, f->key);
        }
        rec = obj;
        key = f->sub;
    }
    if (cJSON_GetObjectItemCaseSensitive(rec, key))
        cJSON_ReplaceItemInObjectCaseSensitive(rec, key, value);
    else
        cJSON_AddItemToObject(rec, key, value);
}

static void set_state(lv_obj_t *obj, lv_state_t state, bool on)
{
    if (on) lv_obj_add_state(obj, state);
    else    lv_obj_remove_state(obj, state);
}

static void set_enabled(lv_obj_t *obj, bool on)
{
    set_state(obj, LV_STATE_DISABLED, !on);
}

static void set_hidden(lv_obj_t *obj, bool hidden)
{
    if (hidden) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else        lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

static cJSON *current(void)
{
    return cJSON_GetArrayItem(p.edit, p.idx);
}

static void set_status(const char *text)
{
    lv_label_set_text(*p.s->status, text);
}

static void request(void)
{
    char msg[64];
    snprintf(msg, sizeof(msg), "{\"cmdGetData\":\"%s\"}", p.s->ssi);
    s_send(msg);
}

static void hide_keyboard(void)
{
    lv_obj_add_flag(*p.s->kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(*p.s->form, FORM_H);
}

/* Bloquea todo lo editable (sin datos o guardando) */
static void lock_form(void)
{
    lv_obj_t *const w[] = { *p.s->save, *p.s->prev, *p.s->next };
    for (size_t i = 0; i < COUNT_OF(w); i++) set_enabled(w[i], false);
    for (int i = 0; i < p.s->n_fields; i++) set_enabled(*p.s->fields[i].w, false);
}

static void unlock_form(void)
{
    lv_obj_t *const w[] = { *p.s->save, *p.s->prev, *p.s->next };
    for (size_t i = 0; i < COUNT_OF(w); i++) set_enabled(w[i], true);
    for (int i = 0; i < p.s->n_fields; i++) set_enabled(*p.s->fields[i].w, true);
    if (p.s->refresh) p.s->refresh(current());
}

/* ---- mostrar y editar ---------------------------------------------------- */

static void show_record(void)
{
    const cJSON *rec = current();
    p.showing = true;
    for (int i = 0; i < p.s->n_fields; i++) {
        const field_t *f = &p.s->fields[i];
        const cJSON *v = jfield(rec, f);
        lv_obj_t *w = *f->w;
        switch (f->type) {
        case F_FLAG:
        case F_BOOL:
            set_state(w, LV_STATE_CHECKED, cJSON_IsTrue(v) || (cJSON_IsNumber(v) && v->valueint == 1));
            break;
        case F_TEXT:
            lv_textarea_set_text(w, cJSON_IsString(v) ? v->valuestring : "");
            break;
        case F_UINT: {
            char num[12];
            snprintf(num, sizeof(num), "%d", cJSON_IsNumber(v) ? v->valueint : 0);
            lv_textarea_set_text(w, num);
            break;
        }
        case F_LIST: {
            int sel = 0;    /* valor fuera de lista: se conserva si no se toca */
            for (int k = 0; k < f->n_values; k++)
                if (cJSON_IsNumber(v) && f->values[k] == v->valueint) sel = k;
            lv_dropdown_set_selected(w, sel);
            break;
        }
        }
    }
    p.showing = false;
    p.s->show_title(rec);
    unlock_form();
}

/* Cada cambio en un widget pasa directo a la copia editada */
static void field_cb(lv_event_t *e)
{
    if (!p.s || p.showing || !p.edit) return;
    const field_t *f = lv_event_get_user_data(e);
    cJSON *rec = current();
    lv_obj_t *w = *f->w;

    switch (f->type) {
    case F_FLAG:
        jset(rec, f, cJSON_CreateNumber(lv_obj_has_state(w, LV_STATE_CHECKED)));
        break;
    case F_BOOL:
        jset(rec, f, cJSON_CreateBool(lv_obj_has_state(w, LV_STATE_CHECKED)));
        break;
    case F_TEXT:
        jset(rec, f, cJSON_CreateString(lv_textarea_get_text(w)));
        break;
    case F_UINT:
        jset(rec, f, cJSON_CreateNumber(atoi(lv_textarea_get_text(w))));
        break;
    case F_LIST: {
        int sel = (int)lv_dropdown_get_selected(w);
        if (sel < f->n_values) jset(rec, f, cJSON_CreateNumber(f->values[sel]));
        break;
    }
    }
    if (p.s->changed) p.s->changed(rec, f);
    if (f->type == F_FLAG || f->type == F_BOOL || f->type == F_LIST) show_record();
}

static void ta_click_cb(lv_event_t *e)
{
    const field_t *f = lv_event_get_user_data(e);
    lv_obj_t *ta = *f->w;
    if (!p.s || lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_obj_t *kb = *p.s->kb;
    lv_keyboard_set_mode(kb, f->type == F_UINT ? LV_KEYBOARD_MODE_NUMBER
                                               : LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(kb, ta);
    lv_obj_remove_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(*p.s->form, FORM_H_KB);
    lv_obj_update_layout(*p.s->form);
    lv_obj_scroll_to_view(ta, LV_ANIM_OFF);
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (p.s && (code == LV_EVENT_READY || code == LV_EVENT_CANCEL)) hide_keyboard();
}

static void move_cb(lv_event_t *e)
{
    int count = cJSON_GetArraySize(p.edit);
    if (!count) return;
    p.idx = (p.idx + (int)(intptr_t)lv_event_get_user_data(e) + count) % count;
    hide_keyboard();
    show_record();
}

/* ---- guardar ------------------------------------------------------------- */

/* La central devuelve las salidas como "OUTPUTS" pero las guarda como "cfgOutputs" */
static const char *post_name(const char *array)
{
    return strcmp(array, "OUTPUTS") == 0 ? "cfgOutputs" : array;
}

/* La central arma su JSON sin escapar: comillas, \ y saltos de linea lo rompen */
static void clean_strings(cJSON *item)
{
    if (cJSON_IsString(item)) {
        for (char *c = item->valuestring; *c; c++) {
            if (*c == '"') *c = '\'';
            else if (*c == '\\') *c = '/';
            else if ((unsigned char)*c < 0x20) *c = ' ';
        }
    }
    for (cJSON *c = item->child; c; c = c->next) clean_strings(c);
}

/* Registros modificados, COMPLETOS: la central lee TOFF si llega TON sin
 * comprobar que exista, asi que no se mandan campos sueltos. */
static char *build_msg(bool *has_changes)
{
    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON *arr = cJSON_AddArrayToObject(set, post_name(p.s->array));
    for (int i = 0; i < cJSON_GetArraySize(p.edit); i++) {
        const cJSON *now = cJSON_GetArrayItem(p.edit, i);
        if (cJSON_Compare(cJSON_GetArrayItem(p.loaded, i), now, true)) continue;
        cJSON *rec = cJSON_Duplicate(now, true);
        clean_strings(rec);
        /* La central envia SEQ_ENABLE como numero pero solo acepta booleano */
        const cJSON *seq = cJSON_GetObjectItemCaseSensitive(rec, "SEQ_ENABLE");
        if (cJSON_IsNumber(seq))
            cJSON_ReplaceItemInObjectCaseSensitive(rec, "SEQ_ENABLE",
                                                   cJSON_CreateBool(seq->valueint != 0));
        cJSON_AddItemToArray(arr, rec);
    }
    *has_changes = cJSON_GetArraySize(arr) > 0;
    char *txt = *has_changes ? cJSON_PrintUnformatted(msg) : NULL;
    cJSON_Delete(msg);
    return txt;
}

static void save_failed(const char *why)
{
    p.save_ticks = 0;
    unlock_form();
    set_status(why);
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.s || !p.loaded || p.save_ticks) return;
    hide_keyboard();

    bool has_changes;
    char *msg = build_msg(&has_changes);
    if (!has_changes) {
        set_status(T("Sin cambios"));
    } else if (!msg || strlen(msg) > MAX_PAYLOAD) {
        set_status(T("Demasiados cambios: guardar por partes"));
    } else {
        lock_form();
        set_status(T("Guardando..."));
        if (s_send(msg)) p.save_ticks = SAVE_TIMEOUT;
        else save_failed(T("Error al enviar"));
    }
    cJSON_free(msg);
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
    if (p.save_ticks && --p.save_ticks == 0) save_failed(T("Sin respuesta al guardar"));
    if (++p.ticks % LOAD_TIMEOUT == 0 && !p.loaded) {
        set_status(T("Sin datos de la central, reintentando..."));
        request();
    }
}

static void close_page(void)
{
    if (!p.s) return;
    lv_timer_delete(p.timer);
    drop_data();
    memset(&p, 0, sizeof(p));
}

/* Al salir de la pantalla (los cambios sin guardar se descartan) */
static void close_cb(lv_event_t *e)
{
    if (p.s == lv_event_get_user_data(e)) close_page();
}

static void open_cb(lv_event_t *e)
{
    close_page();
    p.s = lv_event_get_user_data(e);

    p.showing = true;
    for (int i = 0; i < p.s->n_fields; i++) {
        const field_t *f = &p.s->fields[i];
        if (f->type == F_TEXT || f->type == F_UINT) lv_textarea_set_text(*f->w, "");
        else if (f->type == F_LIST) lv_dropdown_set_selected(*f->w, 0);
        else lv_obj_remove_state(*f->w, LV_STATE_CHECKED);
    }
    p.showing = false;
    lv_label_set_text(*p.s->title, "-");
    lock_form();
    hide_keyboard();
    lv_obj_scroll_to_y(*p.s->form, 0, LV_ANIM_OFF);
    set_status(T("Cargando..."));
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    request();
}

void panel_cfg_list_feed(const char *json, size_t len)
{
    if (!p.s) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *arr = cJSON_GetObjectItemCaseSensitive(root, p.s->array);
    if (cJSON_IsArray(arr) && cJSON_GetArraySize(arr) > 0 && !p.loaded) {
        p.loaded = cJSON_DetachItemViaPointer(root, arr);
        p.edit = cJSON_Duplicate(p.loaded, true);
        if (p.idx >= cJSON_GetArraySize(p.edit)) p.idx = 0;
        show_record();
        set_status("");
    }

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        if (strcmp(res->valuestring, "OK") != 0) {
            save_failed(T("Error al guardar"));
        } else {
            p.save_ticks = 0;
            set_status(T("Guardado"));
            drop_data();            /* releer lo que quedo en la central */
            lock_form();
            p.ticks = 0;
            request();
        }
    }
    cJSON_Delete(root);
}

/* ---- Entradas ------------------------------------------------------------- */

static const int INPUT_TYPES[] = { 1, 4, 5, 9, 10, 11, 12, 19, 21, 22, 23, 24, 25, 26, 27 };
static const int ZONES[] = { 1, 2, 3, 4 };

static const field_t INPUT_FIELDS[] = {
    { &objects.in_enable, F_FLAG, "enable", NULL, NULL, 0 },
    { &objects.in_alias,  F_TEXT, "alias",  NULL, NULL, 0 },
    { &objects.in_type,   F_LIST, "type",   NULL, INPUT_TYPES, COUNT_OF(INPUT_TYPES) },
    { &objects.in_zone,   F_LIST, "zone",   NULL, ZONES, COUNT_OF(ZONES) },
    { &objects.in_url,    F_TEXT, "cam",    "url", NULL, 0 },
};

static void input_title(const cJSON *rec)
{
    int n = jnum(rec, "number") - 1;
    lv_label_set_text_fmt(objects.in_title, "MI(%d) E%d",
                          n / INPUTS_PER_MOD + 1, n % INPUTS_PER_MOD + 1);
}

static void input_refresh(const cJSON *rec)
{
    bool on = jnum(rec, "enable") == 1;
    bool robo = jnum(rec, "type") == INPUT_ROBO;
    set_enabled(objects.in_alias, on);
    set_enabled(objects.in_type, on);
    set_enabled(objects.in_zone, on);
    set_enabled(objects.in_url, on);
    set_hidden(objects.in_zone, !robo);
    set_hidden(objects.in_zone_label, !robo);
}

/* Igual que la web: al cambiar el tipo, zona 1 si es robo y 0 si no */
static void input_changed(cJSON *rec, const field_t *f)
{
    if (f->w == &objects.in_type)
        jset(rec, &INPUT_FIELDS[3], cJSON_CreateNumber(jnum(rec, "type") == INPUT_ROBO));
}

/* ---- Zonas de robo -------------------------------------------------------- */

static const int DEVICES[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

static const field_t ZONE_FIELDS[] = {
    { &objects.rz_enable,  F_FLAG, "Activacion",    NULL, NULL, 0 },
    { &objects.rz_alias,   F_TEXT, "Name",          NULL, NULL, 0 },
    { &objects.rz_devices, F_LIST, "DeclaraAlarma", NULL, DEVICES, COUNT_OF(DEVICES) },
    { &objects.rz_url,     F_TEXT, "camUrl",        NULL, NULL, 0 },
};

static void zone_title(const cJSON *rec)
{
    lv_label_set_text_fmt(objects.rz_title, T("Zona %d"), jnum(rec, "number"));
}

/* ---- Zonas inalambricas (mismos campos que las de robo) --------------------- */

static const field_t WZONE_FIELDS[] = {
    { &objects.wz_enable,  F_FLAG, "Activacion",    NULL, NULL, 0 },
    { &objects.wz_alias,   F_TEXT, "Name",          NULL, NULL, 0 },
    { &objects.wz_devices, F_LIST, "DeclaraAlarma", NULL, DEVICES, COUNT_OF(DEVICES) },
    { &objects.wz_url,     F_TEXT, "camUrl",        NULL, NULL, 0 },
};

static void wzone_title(const cJSON *rec)
{
    lv_label_set_text_fmt(objects.wz_title, T("Zona %d"), jnum(rec, "number"));
}

/* ---- Timers de salidas ---------------------------------------------------- */

static const field_t OUTPUT_FIELDS[] = {
    { &objects.ot_enable,   F_BOOL, "ENABLE",     NULL, NULL, 0 },
    { &objects.ot_alias,    F_TEXT, "ALIAS",      NULL, NULL, 0 },
    { &objects.ot_ton,      F_UINT, "TON",        NULL, NULL, 0 },
    { &objects.ot_toff,     F_UINT, "TOFF",       NULL, NULL, 0 },
    { &objects.ot_seq,      F_BOOL, "SEQ_ENABLE", NULL, NULL, 0 },
    { &objects.ot_seq_ton,  F_UINT, "SEQ_TON",    NULL, NULL, 0 },
    { &objects.ot_seq_toff, F_UINT, "SEQ_TOFF",   NULL, NULL, 0 },
    { &objects.ot_seq_reps, F_UINT, "SEQ_REPS",   NULL, NULL, 0 },
};

static const char *const RELAY_NAMES[] = {
    "Relé alarma Riesgo 1", "Relé alarma Riesgo 2", "Relé alarma Riesgo 3", "Relé Robo",
};

static int output_module(const cJSON *rec)
{
    return (jnum(rec, "number") - 1) / OUTPUTS_PER_MOD + 1;
}

static void output_title(const cJSON *rec)
{
    int n = jnum(rec, "number");
    if (n >= 1 && n <= (int)COUNT_OF(RELAY_NAMES))
        lv_label_set_text_fmt(objects.ot_title, "M_O%d - %s", output_module(rec), T(RELAY_NAMES[n - 1]));
    else
        lv_label_set_text_fmt(objects.ot_title, T("M_O%d - Relé %d"), output_module(rec), n);
}

static void output_refresh(const cJSON *rec)
{
    bool on = jnum(rec, "ENABLE");
    bool seq = on && jnum(rec, "SEQ_ENABLE");
    set_enabled(objects.ot_alias, on);
    set_enabled(objects.ot_ton, on);
    set_enabled(objects.ot_toff, on);
    set_enabled(objects.ot_seq, on);
    set_enabled(objects.ot_seq_ton, seq);
    set_enabled(objects.ot_seq_toff, seq);
    set_enabled(objects.ot_seq_reps, seq);
}

static const list_screen_t SCREENS[] = {
    { "SSI_CONFIGENTRADAS", "cfgInputs", INPUT_FIELDS, COUNT_OF(INPUT_FIELDS),
      &objects.inputs, &objects.in_status, &objects.in_save, &objects.in_form,
      &objects.in_title, &objects.in_prev, &objects.in_next, &objects.in_kb,
      input_title, input_refresh, input_changed },
    { "SSI_RZONES", "cfgZonesRobo", ZONE_FIELDS, COUNT_OF(ZONE_FIELDS),
      &objects.rob_zones, &objects.rz_status, &objects.rz_save, &objects.rz_form,
      &objects.rz_title, &objects.rz_prev, &objects.rz_next, &objects.rz_kb,
      zone_title, NULL, NULL },
    { "SSI_IZONES", "cfgZones", WZONE_FIELDS, COUNT_OF(WZONE_FIELDS),
      &objects.wireless_zones, &objects.wz_status, &objects.wz_save, &objects.wz_form,
      &objects.wz_title, &objects.wz_prev, &objects.wz_next, &objects.wz_kb,
      wzone_title, NULL, NULL },
    { "SSI_TOUTPUTS", "OUTPUTS", OUTPUT_FIELDS, COUNT_OF(OUTPUT_FIELDS),
      &objects.outputs, &objects.ot_status, &objects.ot_save, &objects.ot_form,
      &objects.ot_title, &objects.ot_prev, &objects.ot_next, &objects.ot_kb,
      output_title, output_refresh, NULL },
};

void panel_cfg_list_init(panel_cfg_send_t send)
{
    s_send = send;
    for (size_t n = 0; n < COUNT_OF(SCREENS); n++) {
        const list_screen_t *s = &SCREENS[n];
        void *ud = (void *)s;

        /* Sin CLICKABLE no se puede arrastrar desde el fondo para hacer scroll */
        lv_obj_add_flag(*s->form, LV_OBJ_FLAG_CLICKABLE);

        for (int i = 0; i < s->n_fields; i++) {
            const field_t *f = &s->fields[i];
            lv_obj_add_event_cb(*f->w, field_cb, LV_EVENT_VALUE_CHANGED, (void *)f);
            if (f->type == F_TEXT || f->type == F_UINT)
                lv_obj_add_event_cb(*f->w, ta_click_cb, LV_EVENT_CLICKED, (void *)f);
            if (f->type == F_UINT) {
                lv_textarea_set_accepted_chars(*f->w, "0123456789");
                lv_textarea_set_max_length(*f->w, NUM_MAX_LEN);
            }
        }
        lv_obj_add_event_cb(*s->prev, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
        lv_obj_add_event_cb(*s->next, move_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
        lv_obj_add_event_cb(*s->kb, kb_cb, LV_EVENT_ALL, NULL);
        lv_obj_add_event_cb(*s->save, save_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(*s->screen, open_cb, LV_EVENT_SCREEN_LOADED, ud);
        lv_obj_add_event_cb(*s->screen, close_cb, LV_EVENT_SCREEN_UNLOAD_START, ud);
    }
}
