#ifndef PANEL_CFG_LIST_H
#define PANEL_CFG_LIST_H

#include <stddef.h>
#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Conecta las pantallas Inputs, RobZones y Outputs (EEZ). Llamar tras ui_init(), con el lock de LVGL. */
void panel_cfg_list_init(panel_cfg_send_t send);

/* Pasar cada trama recibida; solo actúa si una de esas pantallas está abierta. */
void panel_cfg_list_feed(const char *json, size_t len);

#endif
