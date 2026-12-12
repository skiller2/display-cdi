/* Ventana emergente con el QR de la versión en internet de la central.
 * La URL es QR_URL_BASE + la MAC que manda la central en cada keepalive
 * (panel_model), tal como llega: https://cdi.efaisa.com.ar/7C-87-CE-CB-42-3C
 * El botón queda deshabilitado mientras la central no tenga internet
 * (barstatus.RED en false, o todavía sin barstatus). */
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "panel_model.h"
#include "panel_qr.h"
#include "i18n.h"

#define QR_URL_BASE   "https://cdi.efaisa.com.ar/"
#define QR_SIZE       240     /* px del código */
#define QR_MARGIN     12      /* zona blanca alrededor: los lectores la necesitan */
#define QR_POLL_MS    500     /* cada cuánto se revisa RED para el botón */

static lv_obj_t *s_btn;       /* botón Config > cfg_qr */
static lv_obj_t *s_overlay;   /* fondo oscuro + ventana (NULL: cerrada) */

static bool central_online(void)
{
    const panel_model_t *m = panel_model_get();
    return m->status.valid && m->status.red && m->mac[0];
}

static void qr_close(void)
{
    if (s_overlay) { lv_obj_delete(s_overlay); s_overlay = NULL; }
}

static void close_cb(lv_event_t *e)
{
    (void)e;
    qr_close();
}

void panel_qr_show(void)
{
    qr_close();
    if (!central_online()) return;

    char url[sizeof(QR_URL_BASE) + sizeof(panel_model_get()->mac)];
    snprintf(url, sizeof(url), "%s%s", QR_URL_BASE, panel_model_get()->mac);

    /* Fondo: tapa la pantalla y cierra al tocar fuera de la ventana */
    s_overlay = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_overlay);
    lv_obj_set_size(s_overlay, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_color(s_overlay, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(s_overlay, LV_OPA_60, 0);
    lv_obj_add_flag(s_overlay, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_overlay, close_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *box = lv_obj_create(s_overlay);
    lv_obj_set_size(box, 520, LV_SIZE_CONTENT);
    lv_obj_center(box);
    lv_obj_set_style_bg_color(box, lv_color_hex(0x333333), 0);
    lv_obj_set_style_border_color(box, lv_color_hex(0x4d4d4d), 0);
    lv_obj_set_style_border_width(box, 1, 0);
    lv_obj_set_style_radius(box, 12, 0);
    lv_obj_set_style_pad_all(box, 14, 0);
    lv_obj_set_style_pad_row(box, 10, 0);
    lv_obj_set_style_text_color(box, lv_color_white(), 0);
    lv_obj_set_flex_flow(box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(box, LV_OBJ_FLAG_CLICKABLE);     /* el toque en la ventana no la cierra */

    /* Aclaración: qué es este código */
    lv_obj_t *info = lv_label_create(box);
    lv_obj_set_width(info, LV_PCT(100));
    lv_obj_set_style_text_font(info, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_align(info, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(info, LV_LABEL_LONG_WRAP);
    lv_label_set_text(info, T("Escanear para conectarse a la versión en internet de la central"));

    lv_obj_t *qr = lv_qrcode_create(box);
    lv_qrcode_set_size(qr, QR_SIZE);
    lv_qrcode_set_dark_color(qr, lv_color_black());
    lv_qrcode_set_light_color(qr, lv_color_white());
    lv_obj_set_style_border_color(qr, lv_color_white(), 0);
    lv_obj_set_style_border_width(qr, QR_MARGIN, 0);
    lv_qrcode_update(qr, url, strlen(url));

    lv_obj_t *link = lv_label_create(box);
    lv_obj_set_style_text_font(link, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(link, lv_color_hex(0xcccccc), 0);
    lv_label_set_text(link, url);

    lv_obj_t *btn = lv_button_create(box);
    lv_obj_set_size(btn, 160, 52);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x4a4a4a), 0);
    lv_obj_set_style_radius(btn, 12, 0);
    lv_obj_add_event_cb(btn, close_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_20, 0);
    lv_label_set_text(lbl, T("Cerrar"));
    lv_obj_center(lbl);
}

static void open_cb(lv_event_t *e)
{
    (void)e;
    panel_qr_show();
}

/* Habilita el botón solo con la central en internet; si se cae, cierra la ventana */
static void poll_cb(lv_timer_t *t)
{
    (void)t;
    bool online = central_online();
    if (online == !lv_obj_has_state(s_btn, LV_STATE_DISABLED)) return;
    if (online) {
        lv_obj_remove_state(s_btn, LV_STATE_DISABLED);
    } else {
        lv_obj_add_state(s_btn, LV_STATE_DISABLED);
        qr_close();
    }
}

void panel_qr_init(lv_obj_t *btn)
{
    if (!btn) return;
    s_btn = btn;
    lv_obj_add_event_cb(btn, open_cb, LV_EVENT_CLICKED, NULL);
    /* Atenuado mientras está deshabilitado (igual que los botones de comando de Main) */
    lv_obj_set_style_opa(btn, LV_OPA_40, LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_add_state(btn, LV_STATE_DISABLED);       /* hasta que llegue RED = true */
    lv_timer_create(poll_cb, QR_POLL_MS, NULL);
    poll_cb(NULL);
}
