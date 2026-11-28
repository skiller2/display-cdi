#ifndef PANEL_CFG_FACTORY_H
#define PANEL_CFG_FACTORY_H

#include <stddef.h>
#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Conecta el boton y panel de valores de fabrica (EEZ). Llamar tras ui_init(), con el lock de LVGL.
 * go_home: se llama unos segundos despues de que la central responde OK. */
void panel_cfg_factory_init(panel_cfg_send_t send, void (*go_home)(void));

/* Pasar cada trama recibida; solo actúa mientras espera la respuesta. */
void panel_cfg_factory_feed(const char *json, size_t len);

#endif
