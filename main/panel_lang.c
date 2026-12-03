/* Selector de idioma: botón "Idioma" en Config (DISPLAY) y panel lang_panel, diseñados en EEZ.
 * Elegir un idioma lo guarda y reinicia el display; el actual queda marcado. */
#include "panel_lang.h"
#include "i18n.h"
#include "screens.h"

#define CURRENT_BORDER_COLOR 0xff5252
#define CURRENT_BORDER_WIDTH 4

static lv_obj_t *lang_button(lang_t lang)
{
    switch (lang) {
    case LANG_ES: return objects.lang_es;
    case LANG_EN: return objects.lang_en;
    case LANG_PT: return objects.lang_pt;
    case LANG_IT: return objects.lang_it;
    default:      return NULL;
    }
}

static void open_cb(lv_event_t *e)
{
    (void)e;
    lv_obj_remove_flag(objects.lang_panel, LV_OBJ_FLAG_HIDDEN);
}

static void close_panel(void)
{
    lv_obj_add_flag(objects.lang_panel, LV_OBJ_FLAG_HIDDEN);
}

static void cancel_cb(lv_event_t *e)
{
    (void)e;
    close_panel();
}

static void choose_cb(lv_event_t *e)
{
    lang_t lang = (lang_t)(intptr_t)lv_event_get_user_data(e);
    if (lang == i18n_lang()) {
        close_panel();
        return;
    }
    i18n_set_and_restart(lang);
}

static void screen_unload_cb(lv_event_t *e)
{
    (void)e;
    close_panel();
}

void panel_lang_init(void)
{
    lv_obj_add_event_cb(objects.cfg_lang, open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(objects.lang_cancel, cancel_cb, LV_EVENT_CLICKED, NULL);
    for (int l = 0; l < LANG_COUNT; l++) {
        lv_obj_t *b = lang_button((lang_t)l);
        lv_obj_add_event_cb(b, choose_cb, LV_EVENT_CLICKED, (void *)(intptr_t)l);
        if (l == (int)i18n_lang()) {
            lv_obj_set_style_border_color(b, lv_color_hex(CURRENT_BORDER_COLOR), 0);
            lv_obj_set_style_border_width(b, CURRENT_BORDER_WIDTH, 0);
        }
    }
    lv_obj_add_event_cb(objects.config, screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}
