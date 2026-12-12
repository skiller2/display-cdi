#pragma once
/* Ventana emergente con el QR de la versión en internet de la central:
 * https://cdi.efaisa.com.ar/<MAC de la central>. */
#include "lvgl.h"

/* Conecta el botón que abre la ventana (Config > cfg_qr) y lo habilita solo
 * con la central en internet. Con el lock de LVGL. */
void panel_qr_init(lv_obj_t *btn);

/* Abre la ventana (si ya está abierta, la rehace); no hace nada si la central
 * no tiene internet (barstatus.RED). Con el lock de LVGL. */
void panel_qr_show(void);
