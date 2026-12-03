#pragma once
/* Textos ES copiados de cdi/web/src/dictionary.js (spec 001).
 * Con tildes: las fuentes de main/fonts (tools/gen_fonts.py) incluyen Latin-1. */

#define TXT_LINE_NAME   "Línea "
#define TXT_INPUT_NAME  "Entrada "
#define TXT_SERVER_CONN "Sin conexión con la central"

/* Sin barras (estado normal), como normalized-info del widget */
#define TXT_INSTALL_NAME "CDI"                  /* el widget usa cfgGeneral.NAME; default "CDI" */
#define TXT_NORMALIZED   "Equipo normalizado"

/* Barras de estado general (barstatus) en bars_list: título + texto,
 * iguales a updateStatusBarIcons() del widget (cdi/widget) */
#define TXT_ST_FALLA       "Falla"
#define TXT_ST_DESCONEXION "Desconexión"
#define TXT_ST_TIERRA      "Fuga a tierra"
#define TXT_ST_TEST        "Equipo en prueba"
#define TXT_ST_EXTINCION   "Extinción"
#define TXT_ST_BATERIA     "Batería"
#define TXT_ST_BAT_FALLA   "Falla %d%%"
#define TXT_ST_ALIM        "Alimentación"
#define TXT_ST_RED         "Red"
#define TXT_ST_UNKNOWN     "Desconocido"

#define TXT_ACK_INPUT_HDR   "Aceptación"
#define TXT_ACK_INPUT_TXT   "Entrada de aceptación recibida"
#define TXT_RESET_INPUT_HDR "Reset"
#define TXT_RESET_INPUT_TXT "Reset enviado correctamente"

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
