#pragma once
#include "i18n.h"
/* Textos ES copiados de cdi/web/src/dictionary.js (spec 001).
 * Con tildes: las fuentes de main/fonts (tools/gen_fonts.py) incluyen Latin-1.
 * Cada texto pasa por T(): se ve en el idioma elegido (main/i18n/textos.csv). */

#define TXT_LINE_NAME   T("Línea ")
#define TXT_INPUT_NAME  T("Entrada ")
#define TXT_SERVER_CONN T("Sin conexión con la central")

/* Sin barras (estado normal), como normalized-info del widget */
#define TXT_INSTALL_NAME "CDI"                  /* el widget usa cfgGeneral.NAME; default "CDI" */
#define TXT_NORMALIZED   T("Equipo normalizado")

/* Barras de estado general (barstatus) en bars_list: título + texto,
 * iguales a updateStatusBarIcons() del widget (cdi/widget) */
#define TXT_ST_FALLA       T("Falla")
#define TXT_ST_DESCONEXION T("Desconexión")
#define TXT_ST_TIERRA      T("Fuga a tierra")
#define TXT_ST_TEST        T("Equipo en prueba")
#define TXT_ST_EXTINCION   T("Extinción")
#define TXT_ST_BATERIA     T("Batería")
#define TXT_ST_BAT_FALLA   T("Falla %d%%")
#define TXT_ST_ALIM        T("Alimentación")
#define TXT_ST_RED         T("Red")
#define TXT_ST_UNKNOWN     T("Desconocido")

#define TXT_ACK_INPUT_HDR   T("Aceptación")
#define TXT_ACK_INPUT_TXT   T("Entrada de aceptación recibida")
#define TXT_RESET_INPUT_HDR T("Reset")
#define TXT_RESET_INPUT_TXT T("Reset enviado correctamente")

/* statusLyE.es, índice = código de estado */
static const char *const TXT_STATUS[] = {
    "Normal", "Alarma", "Alarma", "Pre alarma", "Alarma Técnica", "Falla",
    "Línea abierta", "Línea en corto", "Excluida", "Pulsador de Descarga Manual PDM",
    "Aceptación", "Reset", "Aborto", "Sistema inicializado", "Silenciar sirena",
    "Batería baja", "Batería completa", "Falla alimentación", "Alimentación OK", "Robo",
    "Keep Alive", "Puerta Abierta", "Presencia", "Temperatura",
    "Baja Presión Cilindro / Red", "Corte de Suministro", "Evacuación",
    "Modo Manual", "Test", "Modo Automático", "Test Desactivado", "Test Activado",
};
#define TXT_STATUS_N ((int)(sizeof(TXT_STATUS) / sizeof(TXT_STATUS[0])))
