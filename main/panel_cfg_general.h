#ifndef PANEL_CFG_GENERAL_H
#define PANEL_CFG_GENERAL_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

/* Envío de un JSON a la central (trama UART) */
typedef bool (*panel_cfg_send_t)(const char *json);

/* Conecta los widgets de la pantalla General (EEZ). Llamar tras ui_init(), con el lock de LVGL.
 * time_set avisa la hora que se mandó a la central, para que el display la siga. */
void panel_cfg_general_init(panel_cfg_send_t send, void (*time_set)(time_t));

/* Pasar cada trama recibida; solo actúa si la página está abierta. */
void panel_cfg_general_feed(const char *json, size_t len);

#endif
