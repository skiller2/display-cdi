/* Idioma del display: tabla de traducciones (main/i18n_table.c, generada desde
 * main/i18n/textos.csv por tools/gen_i18n.py), idioma guardado en NVS y formato de fecha. */
#include <stdlib.h>
#include <string.h>
#include "esp_log.h"
#include "esp_system.h"
#include "nvs.h"
#include "lvgl.h"
#include "src/display/lv_display_private.h"   /* lista de pantallas (screens, screen_cnt) */
#include "i18n.h"

#define NVS_NAMESPACE "disp_cfg"
#define NVS_KEY_LANG  "lang"

extern const i18n_row_t I18N_ROWS[];
extern const size_t I18N_ROWS_N;
extern const i18n_eez_row_t I18N_EEZ_ROWS[];
extern const size_t I18N_EEZ_ROWS_N;

/* Idioma de los textos de EEZ (i18n_eez.cpp: eez::flow::g_selectedLanguage es C++) */
void i18n_eez_set_language(int index);

static const char *TAG = "I18N";
static lang_t s_lang = LANG_ES;

static int cmp_row(const void *key, const void *row)
{
    return strcmp((const char *)key, ((const i18n_row_t *)row)->es);
}

const char *T(const char *es)
{
    if (!es || s_lang == LANG_ES) return es;
    const i18n_row_t *row = bsearch(es, I18N_ROWS, I18N_ROWS_N, sizeof(I18N_ROWS[0]), cmp_row);
    return row ? row->tr[s_lang - 1] : es;
}

static int cmp_eez_row(const void *key, const void *row)
{
    return strcmp((const char *)key, ((const i18n_eez_row_t *)row)->id);
}

const char *_(const char *id)
{
    if (!id) return "";
    const i18n_eez_row_t *row = bsearch(id, I18N_EEZ_ROWS, I18N_EEZ_ROWS_N, sizeof(I18N_EEZ_ROWS[0]), cmp_eez_row);
    return row ? row->text[s_lang] : id;
}

lang_t i18n_lang(void)
{
    return s_lang;
}

void i18n_init(void)
{
    uint8_t value = LANG_ES;
    nvs_handle_t h;
    if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u8(h, NVS_KEY_LANG, &value);
        nvs_close(h);
    }
    s_lang = value < LANG_COUNT ? (lang_t)value : LANG_ES;
    i18n_eez_set_language(s_lang);
    ESP_LOGI(TAG, "idioma %d", (int)s_lang);
}

void i18n_set_and_restart(lang_t lang)
{
    if (lang >= LANG_COUNT) return;
    nvs_handle_t h;
    if (nvs_open(NVS_NAMESPACE, NVS_READWRITE, &h) == ESP_OK) {
        if (nvs_set_u8(h, NVS_KEY_LANG, (uint8_t)lang) == ESP_OK) nvs_commit(h);
        nvs_close(h);
    }
    ESP_LOGI(TAG, "idioma %d: reinicio", (int)lang);
    esp_restart();
}

size_t i18n_format_datetime(char *out, size_t len, const struct tm *tm)
{
    const char *fmt = s_lang == LANG_EN ? "%m/%d/%Y %H:%M:%S" : "%d/%m/%Y %H:%M:%S";
    size_t n = strftime(out, len, fmt, tm);
    if (!n && len) out[0] = '\0';
    return n;
}

static void translate_tree(lv_obj_t *obj)
{
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        const char *ph = lv_textarea_get_placeholder_text(obj);
        if (ph && ph[0]) {
            const char *t = T(ph);
            if (t != ph) lv_textarea_set_placeholder_text(obj, t);
        }
    }
    uint32_t n = lv_obj_get_child_count(obj);
    for (uint32_t i = 0; i < n; i++) translate_tree(lv_obj_get_child(obj, i));
}

void i18n_translate_placeholders(void)
{
    if (s_lang == LANG_ES) return;
    lv_display_t *disp = lv_display_get_default();
    for (uint32_t i = 0; disp && i < disp->screen_cnt; i++) translate_tree(disp->screens[i]);
}
