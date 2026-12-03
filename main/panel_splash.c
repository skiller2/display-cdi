/* Animacion de inicio y carga de datos. Pantalla "Splash" (sp_*) disenada en EEZ.
 *
 * El display pide estado, lineas y usuarios (uno por vez) apenas la central
 * responde; la barra avanza con cada etapa recibida. La pantalla termina al
 * completar las etapas o al cumplir el maximo. La carga sigue en segundo plano
 * hasta completarse, y se repite si la central vuelve tras estar desconectada.
 * Una alarma o extincion corta la animacion: nunca debe taparlas. */
#include <stdio.h>
#include <string.h>
#include "panel_splash.h"
#include "panel_model.h"
#include "screens.h"
#include "ui.h"
#include "lvgl.h"
#include "i18n.h"

#define PERIOD_MS        50
#define MIN_MS           2000   /* para que no parpadee */
#define MAX_MS           12000  /* Main ya avisa si no hay conexion */
#define DONE_MS          700    /* tiempo para ver la barra completa */
#define LOGO_FADE_MS     900
#define EXIT_FADE_MS     300    /* paso a Main */
#define REQUEST_GAP_MS   300    /* tras una respuesta: la central lee de a una trama */
#define RETRY_MS         3000   /* las lineas tardan ~2 s a 9600 baudios */
#define LOST_MS          5000   /* sin tramas: al volver se pide todo otra vez */
#define BAR_WIDTH        400    /* ancho de sp_bar en EEZ */
#define BAR_MIN_WIDTH    12

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

static const struct {
    const char *ssi, *key, *text;   /* pedido, clave de la respuesta, texto */
} STEPS[] = {
    { "SSI_BARRAESTADOS", "\"barstatus\"", "Cargando estado..." },
    { "SSI_ESTADOLINEAS", "\"LINEAS\"",    "Cargando líneas y entradas..." },
    { "SSI_GETUSUARIOS",  "\"USR\"",       "Cargando usuarios..." },
};
#define ALL_STEPS ((1u << COUNT_OF(STEPS)) - 1)

static panel_cfg_send_t s_send;
static unsigned s_got;              /* bit por etapa recibida */
static bool s_splash, s_lost;
static int s_asked = -1;            /* etapa pedida y sin responder */
static uint32_t s_start, s_done_at, s_asked_at, s_answered_at;

void panel_splash_feed(const char *json)
{
    for (size_t i = 0; i < COUNT_OF(STEPS); i++) {
        if (!(s_got & (1u << i)) && strstr(json, STEPS[i].key)) {
            s_got |= 1u << i;
            s_answered_at = lv_tick_get();
        }
    }
}

/* Pide la primera etapa que falte, de a una */
static void request_missing(void)
{
    for (size_t i = 0; i < COUNT_OF(STEPS); i++) {
        if (s_got & (1u << i)) continue;
        bool waiting = s_asked == (int)i && lv_tick_elaps(s_asked_at) < RETRY_MS;
        if (waiting || lv_tick_elaps(s_answered_at) < REQUEST_GAP_MS) return;
        char msg[64];
        snprintf(msg, sizeof(msg), "{\"cmdGetData\":\"%s\"}", STEPS[i].ssi);
        s_send(msg);
        s_asked = (int)i;
        s_asked_at = lv_tick_get();
        return;
    }
}

static void finish(bool urgent)
{
    s_splash = false;
    eez_flow_set_screen(SCREEN_ID_MAIN, urgent ? LV_SCR_LOAD_ANIM_NONE : LV_SCR_LOAD_ANIM_FADE_IN,
                        urgent ? 0 : EXIT_FADE_MS, 0);
}

static void set_bar(int width)
{
    lv_obj_set_width(objects.sp_bar_fill, width < BAR_MIN_WIDTH ? BAR_MIN_WIDTH : width);
}

/* Barra y texto segun lo realmente recibido: conexion + cada etapa */
static void show_progress(bool connected)
{
    int done = connected ? 1 : 0;
    const char *text = NULL;
    for (size_t i = 0; i < COUNT_OF(STEPS); i++) {
        if (s_got & (1u << i)) done++;
        else if (!text) text = T(STEPS[i].text);
    }
    set_bar(BAR_WIDTH * done / (int)(COUNT_OF(STEPS) + 1));
    if (!connected) return;         /* queda el texto de EEZ */
    if (!text) text = T("Listo");
    if (strcmp(lv_label_get_text(objects.sp_status), text) != 0)
        lv_label_set_text(objects.sp_status, text);
}

static void splash_tick(bool connected)
{
    const panel_model_t *m = panel_model_get();
    uint32_t elapsed = lv_tick_elaps(s_start);

    if (m->status.valid && (m->status.alarma || m->status.extincion)) {
        finish(true);
        return;
    }
    show_progress(connected);
    if (connected && s_got == ALL_STEPS) {
        if (!s_done_at) s_done_at = lv_tick_get();
        if (elapsed >= MIN_MS && lv_tick_elaps(s_done_at) >= DONE_MS) finish(false);
    } else if (elapsed >= MAX_MS) {
        finish(false);
    }
}

static void timer_cb(lv_timer_t *t)
{
    (void)t;
    uint32_t last_rx = panel_model_get()->last_rx_ms;
    bool connected = last_rx && lv_tick_elaps(last_rx) < LOST_MS;

    if (last_rx && !connected) s_lost = true;
    if (connected) {
        if (s_lost) {               /* la central volvio: datos pueden haber cambiado */
            s_lost = false;
            s_got = 0;
            s_asked = -1;
        }
        request_missing();
    }
    if (s_splash) splash_tick(connected);
}

void panel_splash_start(panel_cfg_send_t send)
{
    s_send = send;
    s_start = lv_tick_get();
    s_splash = true;
    set_bar(BAR_MIN_WIDTH);
    eez_flow_set_screen(SCREEN_ID_SPLASH, LV_SCR_LOAD_ANIM_NONE, 0, 0);
    lv_obj_fade_in(objects.sp_logo, LOGO_FADE_MS, 0);
    lv_timer_create(timer_cb, PERIOD_MS, NULL);
}
