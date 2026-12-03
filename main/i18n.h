#ifndef I18N_H
#define I18N_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Idiomas del display. El orden es el de main/i18n/textos.csv y el de EEZ. */
typedef enum { LANG_ES, LANG_EN, LANG_PT, LANG_IT, LANG_COUNT } lang_t;

/* Fila de la tabla generada (main/i18n_table.c): español y sus traducciones en/pt/it */
typedef struct {
    const char *es;
    const char *tr[LANG_COUNT - 1];
} i18n_row_t;

/* Fila de los textos de EEZ: id del recurso y texto en es/en/pt/it */
typedef struct {
    const char *id;
    const char *text[LANG_COUNT];
} i18n_eez_row_t;

/* Lee el idioma guardado (NVS) y lo aplica a los textos de EEZ.
 * Llamar después de nvs_flash_init() y ANTES de ui_init(): EEZ traduce al crear las pantallas. */
void i18n_init(void);

lang_t i18n_lang(void);

/* Guarda el idioma y reinicia el display (las pantallas se crean de nuevo en ese idioma). */
void i18n_set_and_restart(lang_t lang);

/* Traducción de un texto en español (si no está en la tabla, devuelve el mismo texto).
 * Un texto con %d / %s mantiene los mismos especificadores en todos los idiomas. */
const char *T(const char *es);

/* Fecha y hora: dd/mm/aaaa (es, pt, it) o mm/dd/aaaa (en). */
size_t i18n_format_datetime(char *out, size_t len, const struct tm *tm);

/* Los textos de ayuda (placeholder) de los campos no son traducibles en EEZ:
 * se traducen recorriendo las pantallas. Llamar después de ui_init(). */
void i18n_translate_placeholders(void);

#ifdef __cplusplus
}
#endif

#ifndef __cplusplus
/* EEZ genera _("id") para cada texto traducible y no la define: la da i18n.c.
 * Solo en C: el código C++ de EEZ no la usa. */
const char *_(const char *id);
#endif

#endif
