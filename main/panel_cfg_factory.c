/* "Restablecer a valores de fabrica" de la CENTRAL (como la web).
 * Boton, confirmacion y animacion (fa_*, sobre Config) disenados en EEZ Studio.
 * Solo se envía al tocar "Sí"; no se reintenta solo.
 * Etapas: enviar -> esperar que la central se calle (reinicio) -> esperar que
 * vuelva -> tilde -> Main. La central no informa avance: no hay porcentaje. */
#include <string.h>
#include "cJSON.h"
#include "panel_cfg_factory.h"
#include "panel_model.h"
#include "screens.h"
#include "i18n.h"

#define PERIOD_MS          200
#define RESULT_TIMEOUT_MS  10000
#define SILENCE_MS         3000    /* sin tramas (keepalive cada 1 s) = reiniciando */
#define RESTART_TIMEOUT_MS 20000   /* plazo para que deje de responder */
#define RETURN_TIMEOUT_MS  60000   /* plazo para que vuelva */
#define HOME_DELAY_MS      2000    /* tiempo para ver el tilde */
#define FACTORY_CMD "{\"cmdSetData\":{\"cfgFactory\":{\"MODE\":\"FULL\"}}}"

typedef enum {
    ST_IDLE,            /* pregunta o mensaje final */
    ST_SENDING,         /* esperando RESULT */
    ST_WAIT_RESTART,    /* OK: esperando que deje de responder */
    ST_WAIT_RETURN,     /* reiniciando: esperando que vuelva */
    ST_DONE,            /* volvio: mostrar tilde e ir a Main */
} state_t;

static state_t s_state;
static uint32_t s_since;        /* inicio de la etapa actual */
static uint32_t s_gone_rx;      /* ultima trama antes del silencio */
static lv_timer_t *s_timer;
static panel_cfg_send_t s_send;
static void (*s_go_home)(void);

static void set_enabled(lv_obj_t *obj, bool on)
{
    if (on) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else    lv_obj_add_state(obj, LV_STATE_DISABLED);
}

static void set_visible(lv_obj_t *obj, bool visible)
{
    if (visible) lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else         lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

static void set_status(const char *text)
{
    lv_label_set_text(objects.fa_status, text);
}

/* Pregunta y botones, o animacion */
static void show_view(bool question, bool spinner, bool tick)
{
    set_visible(objects.fa_q1, question);
    set_visible(objects.fa_q2, question);
    set_visible(objects.fa_q3, question);
    set_visible(objects.fa_yes, question);
    set_visible(objects.fa_no, question);
    set_visible(objects.fa_spinner, spinner);
    set_visible(objects.fa_tick, tick);
}

static void enter(state_t state)
{
    s_state = state;
    s_since = lv_tick_get();
}

static void stop_timer(void)
{
    if (s_timer) lv_timer_delete(s_timer);
    s_timer = NULL;
    s_state = ST_IDLE;
}

/* Termino con problema: mensaje y solo el boton "Cerrar" */
static void fail(const char *text)
{
    stop_timer();
    show_view(false, false, false);
    set_status(text);
    set_visible(objects.fa_no, true);
    set_enabled(objects.fa_no, true);
    lv_label_set_text(lv_obj_get_child(objects.fa_no, 0), T("Cerrar"));
}

static void close_panel(void)
{
    stop_timer();
    set_visible(objects.fa_panel, false);
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    uint32_t elapsed = lv_tick_elaps(s_since);
    uint32_t last_rx = panel_model_get()->last_rx_ms;

    switch (s_state) {
    case ST_SENDING:
        if (elapsed >= RESULT_TIMEOUT_MS) fail(T("Sin respuesta: verificar la central"));
        break;
    case ST_WAIT_RESTART:
        if (lv_tick_elaps(last_rx) >= SILENCE_MS) {
            s_gone_rx = last_rx;
            enter(ST_WAIT_RETURN);
            set_status(T("Central reiniciando..."));
        } else if (elapsed >= RESTART_TIMEOUT_MS) {
            fail(T("OK recibido, pero no se detectó el reinicio"));
        }
        break;
    case ST_WAIT_RETURN:
        if (last_rx != s_gone_rx) {
            enter(ST_DONE);
            show_view(false, false, true);
            set_status(T("Central conectada"));
        } else if (elapsed >= RETURN_TIMEOUT_MS) {
            fail(T("La central no volvió: verificar"));
        }
        break;
    case ST_DONE:
        if (elapsed >= HOME_DELAY_MS) {
            stop_timer();
            s_go_home();      /* al salir de Config se oculta el panel */
        }
        break;
    default:
        break;
    }
}

static void open_cb(lv_event_t *e)
{
    (void)e;
    stop_timer();
    show_view(true, false, false);
    set_status("");
    set_enabled(objects.fa_no, true);
    set_enabled(objects.fa_yes, true);
    lv_label_set_text(lv_obj_get_child(objects.fa_no, 0), T("No"));
    set_visible(objects.fa_panel, true);
}

static void no_cb(lv_event_t *e)
{
    (void)e;
    close_panel();
}

static void yes_cb(lv_event_t *e)
{
    (void)e;
    if (s_state != ST_IDLE || lv_obj_has_state(objects.fa_yes, LV_STATE_DISABLED)) return;
    set_enabled(objects.fa_yes, false);
    if (!s_send(FACTORY_CMD)) {
        fail(T("Error al enviar"));
        return;
    }
    show_view(false, true, false);
    set_status(T("Enviando..."));
    enter(ST_SENDING);
    s_timer = lv_timer_create(timer_cb, PERIOD_MS, NULL);
}

static void screen_unload_cb(lv_event_t *e)
{
    (void)e;
    close_panel();
}

void panel_cfg_factory_feed(const char *json, size_t len)
{
    if (s_state != ST_SENDING) return;
    cJSON *root = cJSON_ParseWithLength(json, len);
    if (!root) return;
    const cJSON *res = cJSON_GetObjectItemCaseSensitive(root, "RESULT");
    if (cJSON_IsString(res)) {
        if (strcmp(res->valuestring, "OK") == 0) {
            enter(ST_WAIT_RESTART);
            set_status(T("Restaurando..."));
        } else {
            fail(T("Error al restaurar"));
        }
    }
    cJSON_Delete(root);
}

void panel_cfg_factory_init(panel_cfg_send_t send, void (*go_home)(void))
{
    s_send = send;
    s_go_home = go_home;
    lv_obj_add_event_cb(objects.cfg_factory, open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.fa_no, no_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.fa_yes, yes_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.config, screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
