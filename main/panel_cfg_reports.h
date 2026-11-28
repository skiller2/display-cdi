#ifndef PANEL_CFG_REPORTS_H
#define PANEL_CFG_REPORTS_H

#include <stddef.h>
#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Conecta los widgets de la pantalla Reports (EEZ). Llamar tras ui_init(), con el lock de LVGL. */
void panel_cfg_reports_init(panel_cfg_send_t send);

/* Pasar cada trama recibida; solo actúa mientras espera una página. */
void panel_cfg_reports_feed(const char *json, size_t len);

#endif
