#ifndef PANEL_SPLASH_H
#define PANEL_SPLASH_H

#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Muestra la animacion de inicio y carga estado, lineas y usuarios.
 * Llamar una vez tras ui_init(), con el lock de LVGL. */
void panel_splash_start(panel_cfg_send_t send);

/* Pasar cada trama recibida (marca las etapas cargadas). */
void panel_splash_feed(const char *json);

#endif
