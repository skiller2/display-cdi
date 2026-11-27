#ifndef PANEL_CFG_USERS_H
#define PANEL_CFG_USERS_H

#include <stddef.h>
#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Conecta los widgets de la pantalla Users (EEZ). Llamar tras ui_init(), con el lock de LVGL. */
void panel_cfg_users_init(panel_cfg_send_t send);

/* Pasar cada trama recibida; solo actúa si la pantalla está abierta. */
void panel_cfg_users_feed(const char *json, size_t len);

#endif
