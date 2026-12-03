/* Pantalla "Devices": dispositivos inalambricos (web /settings/wireless-devices).
 * Diseno en EEZ Studio: tabla wd_table y formulario wd_panel encima.
 *
 * Se envia UN dispositivo por guardado. La central, al dar de baja uno, corta el
 * recorrido de la lista, y mandar solo el cambiado evita pisar el resto.
 */
#include <stdio.h>
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_devices.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS      400
#define LOAD_TIMEOUT   8      /* periodos sin datos -> reintentar */
#define SAVE_TIMEOUT   25     /* periodos sin RESULT -> avisar */
#define PAIR_PERIODS   50     /* 20 s: duracion del emparejamiento en la central */
#define NAME_MAX_LEN   24     /* la central usa char Name[25] */
#define MAX_ZONE       4      /* la central ignora zonas mayores */
#define FORM_H         416    /* alto de wd_panel en EEZ */

/* Columnas: coinciden con los titulos de wd_header en EEZ (784 en total) */
static const int COL_WIDTH[] = { 190, 110, 250, 150, 84 };
#define COLS           5
#define COLOR_ROW      0xffffff
#define COLOR_ROW_ALT  0xeeeeee
#define COLOR_NEW      0xfff59d   /* detectado, sin registrar */

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

static const char *const TYPES[] = { "Pulsador", "Detector" };

static struct {
    lv_timer_t *timer;       /* != NULL: pantalla abierta */
    cJSON *list;             /* cfgInalambricos recibido */
    int editing;             /* fila en edicion */
    int zone_sel, type_sel;  /* seleccion al abrir el formulario */
    int ticks, save_ticks, pair_ticks;
    bool confirm_delete;     /* falta el segundo toque de Eliminar */
} p;

static panel_cfg_send_t s_send;

static void set_status(const char *text)
{
    lv_label_set_text(objects.wd_status, text);
}

static void request(void)
{
    s_send("{\"cmdGetData\":\"SSI_IDEVICES\"}");
}

static int jnum(const cJSON *o, const char *key)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsNumber(v) ? v->valueint : cJSON_IsTrue(v);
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

static void set_hidden(lv_obj_t *obj, bool hidden)
{
    if (hidden) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else        lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

static void set_button_text(lv_obj_t *button, const char *text)
{
    lv_label_set_text(lv_obj_get_child(button, 0), text);
}

/* Habilita segun haya datos y no se este guardando */
static void update_enabled(void)
{
    bool ready = p.list && !p.save_ticks;
    set_enabled(objects.wd_pair, ready && !p.pair_ticks);
    set_enabled(objects.wd_refresh, !p.save_ticks);
    set_enabled(objects.wd_table, ready);
    set_enabled(objects.wd_save, ready);
    set_enabled(objects.wd_delete, ready);
    set_enabled(objects.wd_cancel, !p.save_ticks);
}

/* ---- tabla ---------------------------------------------------------------- */

static void show_table(void)
{
    int count = cJSON_GetArraySize(p.list);
    lv_table_set_row_count(objects.wd_table, count);
    int row = 0;
    const cJSON *d;
    cJSON_ArrayForEach(d, p.list) {
        bool installed = jnum(d, "Instalado") == 1;
        int type = jnum(d, "Tipo");
        char zone[8] = "-";
        if (installed) snprintf(zone, sizeof(zone), "%d", jnum(d, "Zona"));
        const char *cells[COLS] = {
            jtext(d, "Mac"),
            !installed ? T("Sin registrar") : jnum(d, "Desactivado") ? T("No") : T("Sí"),
            installed ? jtext(d, "Name") : "-",
            type >= 0 && type < (int)COUNT_OF(TYPES) ? T(TYPES[type]) : "?",
            zone,
        };
        for (int c = 0; c < COLS; c++)
            lv_table_set_cell_value(objects.wd_table, row, c, cells[c]);
        row++;
    }
    lv_obj_invalidate(objects.wd_table);
}

static void draw_cb(lv_event_t *e)
{
    lv_draw_task_t *task = lv_event_get_draw_task(e);
    lv_draw_dsc_base_t *base = lv_draw_task_get_draw_dsc(task);
    if (base->part != LV_PART_ITEMS) return;
    lv_draw_fill_dsc_t *fill = lv_draw_task_get_fill_dsc(task);
    if (!fill) return;
    const cJSON *d = cJSON_GetArrayItem(p.list, base->id1);
    uint32_t color = d && jnum(d, "Instalado") != 1 ? COLOR_NEW
                   : base->id1 % 2 ? COLOR_ROW_ALT : COLOR_ROW;
    fill->color = lv_color_hex(color);
}

/* ---- formulario ------------------------------------------------------------ */

static void hide_keyboard(void)
{
    lv_obj_add_flag(objects.wd_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.wd_panel, FORM_H);
    lv_obj_scroll_to_y(objects.wd_panel, 0, LV_ANIM_OFF);
}

static void close_form(void)
{
    hide_keyboard();
    set_hidden(objects.wd_panel, true);
    p.confirm_delete = false;
}

/* Editar un dispositivo registrado o registrar uno detectado al emparejar */
static void open_form(int row)
{
    const cJSON *d = cJSON_GetArrayItem(p.list, row);
    if (!d) return;
    bool installed = jnum(d, "Instalado") == 1;
    p.editing = row;
    p.confirm_delete = false;

    lv_label_set_text(objects.wd_panel_title,
                      installed ? T("Editar dispositivo") : T("Registrar dispositivo"));
    /* Al dar de alta la central siempre lo deja habilitado */
    if (!installed || !jnum(d, "Desactivado")) lv_obj_add_state(objects.wd_enable, LV_STATE_CHECKED);
    else lv_obj_remove_state(objects.wd_enable, LV_STATE_CHECKED);
    set_enabled(objects.wd_enable, installed);

    lv_textarea_set_text(objects.wd_name, jtext(d, "Name"));
    lv_textarea_set_text(objects.wd_mac, jtext(d, "Mac"));
    set_enabled(objects.wd_mac, false);
    int type = jnum(d, "Tipo"), zone = jnum(d, "Zona");
    p.type_sel = type >= 0 && type < (int)COUNT_OF(TYPES) ? type : 0;
    p.zone_sel = zone >= 1 && zone <= MAX_ZONE ? zone - 1 : 0;
    lv_dropdown_set_selected(objects.wd_type, p.type_sel);
    lv_dropdown_set_selected(objects.wd_zone, p.zone_sel);

    set_hidden(objects.wd_delete, !installed);
    set_button_text(objects.wd_delete, T("Eliminar"));
    set_hidden(objects.wd_panel, false);
    lv_obj_move_foreground(objects.wd_panel);
    lv_obj_move_foreground(objects.wd_kb);
    set_status("");
}

static void row_cb(lv_event_t *e)
{
    (void)e;
    uint32_t row = LV_TABLE_CELL_NONE, col = LV_TABLE_CELL_NONE;
    lv_table_get_selected_cell(objects.wd_table, &row, &col);
    if (p.list && !p.save_ticks && row != LV_TABLE_CELL_NONE &&
        (int)row < cJSON_GetArraySize(p.list))
        open_form((int)row);
}

static void cancel_cb(lv_event_t *e)
{
    (void)e;
    if (p.save_ticks) return;
    close_form();
    set_status("");
}

static void ta_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target(e);
    if (lv_obj_has_state(ta, LV_STATE_DISABLED)) return;
    lv_keyboard_set_mode(objects.wd_kb, LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(objects.wd_kb, ta);
    lv_obj_remove_flag(objects.wd_kb, LV_OBJ_FLAG_HIDDEN);
    /* El nombre queda arriba del teclado */
}

static void kb_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) hide_keyboard();
}

/* ---- envio ---------------------------------------------------------------- */

/* Envia {"cmdSetData":{"cfgInalambricos":[device]}}; toma posesion de device */
static void send_device(cJSON *device)
{
    cJSON *msg = cJSON_CreateObject();
    cJSON *set = cJSON_AddObjectToObject(msg, "cmdSetData");
    cJSON_AddItemToArray(cJSON_AddArrayToObject(set, "cfgInalambricos"), device);
    char *txt = cJSON_PrintUnformatted(msg);
    if (txt && s_send(txt)) {
        p.save_ticks = SAVE_TIMEOUT;
        set_status(T("Guardando..."));
        update_enabled();
    } else {
        set_status(T("Error al enviar"));
    }
    cJSON_free(txt);
    cJSON_Delete(msg);
}

/* NULL si es valido. La central arma su JSON sin escapar y usa el texto como
 * formato de snprintf: comillas, \ y % romperian el valor. */
static const char *validate(const char *name)
{
    for (const char *c = name; *c; c++)
        if (*c == '"' || *c == '\\' || *c == '%' || (unsigned char)*c < 0x20)
            return T("Nombre: no usar comillas, \\ ni %");
    return NULL;
}

static void save_cb(lv_event_t *e)
{
    (void)e;
    if (!p.list || p.save_ticks) return;
    hide_keyboard();
    const char *name = lv_textarea_get_text(objects.wd_name);
    const char *mac = lv_textarea_get_text(objects.wd_mac);
    const char *error = validate(name);
    if (error) {
        set_status(error);
        return;
    }

    const cJSON *old = cJSON_GetArrayItem(p.list, p.editing);
    bool installed = old && jnum(old, "Instalado") == 1;
    int type = (int)lv_dropdown_get_selected(objects.wd_type);
    int zone = (int)lv_dropdown_get_selected(objects.wd_zone);

    cJSON *d = cJSON_CreateObject();
    if (installed) cJSON_AddNumberToObject(d, "number", jnum(old, "number"));
    cJSON_AddNumberToObject(d, "Instalado", 1);
    cJSON_AddNumberToObject(d, "Desactivado",
                            !lv_obj_has_state(objects.wd_enable, LV_STATE_CHECKED));
    cJSON_AddStringToObject(d, "Name", name);
    cJSON_AddStringToObject(d, "Mac", mac);
    /* Valor fuera de lista (p.ej. zona 5) se conserva si no se toco */
    if (!installed || type != p.type_sel) cJSON_AddNumberToObject(d, "Tipo", type);
    if (!installed || zone != p.zone_sel) cJSON_AddNumberToObject(d, "Zona", zone + 1);
    send_device(d);
}

static void delete_cb(lv_event_t *e)
{
    (void)e;
    if (!p.list || p.save_ticks) return;
    const cJSON *old = cJSON_GetArrayItem(p.list, p.editing);
    if (!old || jnum(old, "Instalado") != 1) return;
    hide_keyboard();
    if (!p.confirm_delete) {            /* borrar no se puede deshacer */
        p.confirm_delete = true;
        set_button_text(objects.wd_delete, T("Confirmar"));
        set_status(T("Tocar Confirmar para eliminar"));
        return;
    }
    cJSON *d = cJSON_CreateObject();
    cJSON_AddNumberToObject(d, "number", jnum(old, "number"));
    cJSON_AddNumberToObject(d, "Instalado", 0);
    send_device(d);
}

/* ---- ciclo de vida -------------------------------------------------------- */

static void reload(void)
{
    close_form();
    cJSON_Delete(p.list);
    p.list = NULL;
    lv_table_set_row_count(objects.wd_table, 0);
    set_status(T("Cargando..."));
    p.ticks = 0;
    update_enabled();
    request();
}

static void refresh_cb(lv_event_t *e)
{
    (void)e;
    if (p.timer && !p.save_ticks) reload();
}

/* cmdPair alterna el modo en la central: el boton queda bloqueado mientras dura */
static void pair_cb(lv_event_t *e)
{
    (void)e;
    if (!p.list || p.save_ticks || p.pair_ticks) return;
    if (s_send("{\"cmdPair\":{}}")) {
        p.pair_ticks = PAIR_PERIODS;
        set_status(T("Emparejando 20 s..."));
    } else {
        set_status(T("Error al enviar"));
    }
    update_enabled();
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    if (p.save_ticks && --p.save_ticks == 0) {
        set_status(T("Sin respuesta al guardar"));
        update_enabled();
    }
    if (p.pair_ticks && --p.pair_ticks == 0) {
        update_enabled();
        if (lv_obj_has_flag(objects.wd_panel, LV_OBJ_FLAG_HIDDEN)) reload();
    }
    if (++p.ticks % LOAD_TIMEOUT == 0 && !p.list) {
        set_status(T("Sin datos de la central, reintentando..."));
        request();
    }
}

/* Al salir de la pantalla */
static void close_cb(lv_event_t *e)
{
    (void)e;
    if (!p.timer) return;
    lv_timer_delete(p.timer);
    cJSON_Delete(p.list);
    memset(&p, 0, sizeof(p));
    close_form();
}

static void open_cb(lv_event_t *e)
{
    close_cb(e);
    p.timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
    reload();
}

void panel_cfg_devices_feed(const char *json, size_t len)
{
    if (!p.timer) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;

    cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "cfgInalambricos");
    if (cJSON_IsArray(list) && !p.list) {       /* lista vacia tambien es valida */
        p.list = cJSON_DetachItemViaPointer(root, list);
        show_table();
        update_enabled();
        if (p.pair_ticks)                    set_status(T("Emparejando..."));
        else if (!cJSON_GetArraySize(p.list)) set_status(T("Sin dispositivos"));
        else                                 set_status(T("Tocar una fila para editar"));
    }

    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res) && p.save_ticks) {
        p.save_ticks = 0;
        if (strcmp(res->valuestring, "OK") != 0) {
            set_status(T("Error al guardar"));
            update_enabled();
        } else {
            reload();               /* releer lo que quedo en la central */
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_devices_init(panel_cfg_send_t send)
{
    s_send = send;

    lv_table_set_column_count(objects.wd_table, COLS);
    for (int c = 0; c < COLS; c++) lv_table_set_column_width(objects.wd_table, c, COL_WIDTH[c]);
    lv_table_set_row_count(objects.wd_table, 0);
    lv_obj_set_scroll_dir(objects.wd_table, LV_DIR_VER);
    lv_obj_add_flag(objects.wd_table, LV_OBJ_FLAG_SEND_DRAW_TASK_EVENTS);
    lv_obj_add_event_cb(objects.wd_table, draw_cb, LV_EVENT_DRAW_TASK_ADDED, NULL);
    lv_obj_add_event_cb(objects.wd_table, row_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_textarea_set_max_length(objects.wd_name, NAME_MAX_LEN);
    lv_obj_add_event_cb(objects.wd_name, ta_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_add_event_cb(objects.wd_kb, kb_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(objects.wd_pair, pair_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.wd_refresh, refresh_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.wd_save, save_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.wd_delete, delete_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.wd_cancel, cancel_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.devices, open_cb, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(objects.devices, close_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
