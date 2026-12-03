#pragma once

#include <stddef.h>
#include "panel_cfg_general.h"   /* panel_cfg_send_t */

/* Llamar con lock LVGL tomado, después de ui_init().
 * send: se usa para pedir los datos de la central (SSI_GETINFOSYS). */
void sys_info_start(panel_cfg_send_t send);

/* Pasar cada trama recibida: toma la información de la central (ci_*). */
void sys_info_feed(const char *json, size_t len);
