#pragma once
/* Pantalla Main (spec 001): dibuja panel_model sobre los widgets de EEZ.
 * Llamar con lock LVGL tomado, después de ui_init(). */
void panel_ui_start(void);

#include <stdbool.h>
#include "lvgl.h"

/* Aviso tipo toast (toast-alert-cdi del widget): abajo al centro, verde si
 * todo bien o rojo si error; se cierra solo (TOAST_MS) o al tocarlo. */
void panel_ui_toast(const char *title, const char *text, bool error);

/* Deshabilita un botón BTN_COOLDOWN_MS tras usarlo, para evitar dobles
 * envíos (buttonsDisabledByCmd del widget). */
void panel_ui_button_cooldown(lv_obj_t *btn);

/* Estado desconocido (fondo gris) hasta que llegue el próximo dato de la
 * central. Llamar tras enviar Reset (igual que systemUnknown del widget). */
void panel_ui_set_unknown(void);
