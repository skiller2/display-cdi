#ifndef LV_FONTS_DECL_H
#define LV_FONTS_DECL_H

/* Fuentes Montserrat con acentos (es/pt/it/en), generadas por tools/gen_fonts.py.
 * Reemplazan a las integradas de LVGL, que se desactivan en sdkconfig: por eso LVGL ya no las
 * declara y hay que hacerlo aca. Se incluye en todo el componente main (-include en CMakeLists). */
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_font_t lv_font_montserrat_16;
extern const lv_font_t lv_font_montserrat_20;
extern const lv_font_t lv_font_montserrat_24;
extern const lv_font_t lv_font_montserrat_32;

#ifdef __cplusplus
}
#endif

#endif /* LV_FONTS_DECL_H */
