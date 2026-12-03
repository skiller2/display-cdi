#ifndef KEYBOARD_ES_H
#define KEYBOARD_ES_H

#include "lvgl.h"

/* Teclado de texto al estilo de un teléfono, con acentos para español, portugués, italiano e inglés.
 * Cuatro filas con "ñ" propia. Al mantener presionada una letra se abre un menú con sus variantes:
 *   a á à â ã ä · e é è ê ë · i í ì î ï · o ó ò ô õ ö · u ú ù û ü · c ç · n ñ · ? ¿ · ! ¡ · - – — · . …
 * Aplicar a cada teclado una vez, con el lock de LVGL tomado. No cambia el teclado numérico ni "1#". */
void keyboard_es_apply(lv_obj_t *kb);

#endif
