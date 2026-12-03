/* Teclado de texto al estilo del de un teléfono: 4 filas, con "ñ" propia, y las letras
 * acentuadas aparecen al MANTENER presionada una letra (a -> á à â ã ä, e -> é è ê ë, ...).
 * Reemplaza los mapas de texto de LVGL (que solo traen ASCII); el numérico y "1#" no cambian. */
#include "keyboard_es.h"

/* Banderas de las teclas, iguales a las de lv_keyboard.c (macros privadas de LVGL) */
#define FUNC_KEY(width) (LV_BUTTONMATRIX_CTRL_NO_REPEAT | LV_BUTTONMATRIX_CTRL_CLICK_TRIG | \
                         LV_BUTTONMATRIX_CTRL_CHECKED | (width))
#define CHECKED(width)  (LV_BUTTONMATRIX_CTRL_CHECKED | (width))
/* Letra: se inserta al soltar con un toque corto (CLICK_TRIG); un toque largo no la inserta y abre
 * las variantes. Sin repeticion, para que mantener presionado no escriba la letra muchas veces. */
#define LETTER(width)   (LV_BUTTONMATRIX_CTRL_POPOVER | LV_BUTTONMATRIX_CTRL_NO_REPEAT | \
                         LV_BUTTONMATRIX_CTRL_CLICK_TRIG | (width))
#define PUNCT(width)    (LV_BUTTONMATRIX_CTRL_POPOVER | (width))

#define KEY_FONT        (&lv_font_montserrat_24)   /* teclas: tiene Latin-1 (main/fonts) */
#define VARIANT_FONT    (&lv_font_montserrat_24)
#define VARIANT_W       64          /* ancho de cada variante del menu */
#define VARIANT_H       60
#define VARIANT_LIFT    110         /* cuanto sube el menu sobre el dedo */
#define SCREEN_W        800
#define SCREEN_MARGIN   6
#define MAX_VARIANTS    6

/* Filas: letras 10 + ñ, tercera fila con shift y borrar, cuarta con símbolos, coma, espacio,
 * nueva línea (en campos de una línea LVGL la toma como OK) y OK.
 * Todas suman el mismo ancho (40). */
static const char *const MAP_LOWER[] = {
    "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "\n",
    "a", "s", "d", "f", "g", "h", "j", "k", "l", "ñ", "\n",
    "ABC", "z", "x", "c", "v", "b", "n", "m", LV_SYMBOL_BACKSPACE, "\n",
    "1#", ",", LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, ".", LV_SYMBOL_NEW_LINE, LV_SYMBOL_OK, ""
};
static const char *const MAP_UPPER[] = {
    "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "\n",
    "A", "S", "D", "F", "G", "H", "J", "K", "L", "Ñ", "\n",
    "abc", "Z", "X", "C", "V", "B", "N", "M", LV_SYMBOL_BACKSPACE, "\n",
    "1#", ",", LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, ".", LV_SYMBOL_NEW_LINE, LV_SYMBOL_OK, ""
};

/* Una entrada por tecla, en el mismo orden que el mapa (los "\n" no cuentan) */
static const lv_buttonmatrix_ctrl_t CTRL[] = {
    LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4),
    LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4),
    FUNC_KEY(6), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), LETTER(4), CHECKED(6),
    FUNC_KEY(6), PUNCT(4), CHECKED(3), 10, CHECKED(3), PUNCT(4), CHECKED(4), FUNC_KEY(6),
};

/* ---- variantes por letra ------------------------------------------------- */

typedef struct {
    const char *key;
    const char *variants[MAX_VARIANTS];   /* NULL al final */
} variants_t;

static const variants_t VARIANTS[] = {
    { "a", { "á", "à", "â", "ã", "ä", NULL } }, { "A", { "Á", "À", "Â", "Ã", "Ä", NULL } },
    { "e", { "é", "è", "ê", "ë", NULL } },      { "E", { "É", "È", "Ê", "Ë", NULL } },
    { "i", { "í", "ì", "î", "ï", NULL } },      { "I", { "Í", "Ì", "Î", "Ï", NULL } },
    { "o", { "ó", "ò", "ô", "õ", "ö", NULL } }, { "O", { "Ó", "Ò", "Ô", "Õ", "Ö", NULL } },
    { "u", { "ú", "ù", "û", "ü", NULL } },      { "U", { "Ú", "Ù", "Û", "Ü", NULL } },
    { "c", { "ç", NULL } },                     { "C", { "Ç", NULL } },
    { "n", { "ñ", NULL } },                     { "N", { "Ñ", NULL } },
    { "?", { "¿", NULL } },                     { "!", { "¡", NULL } },
    { "-", { "–", "—", NULL } },                { ".", { "…", NULL } },
};

static const variants_t *find_variants(const char *key)
{
    for (size_t i = 0; i < sizeof(VARIANTS) / sizeof(VARIANTS[0]); i++)
        if (lv_strcmp(VARIANTS[i].key, key) == 0) return &VARIANTS[i];
    return NULL;
}

/* ---- menu de variantes --------------------------------------------------- */

static lv_obj_t *s_overlay;                      /* capa que atrapa los toques de afuera */
static lv_obj_t *s_kb;                           /* teclado que lo abrio */
static const char *s_map[MAX_VARIANTS + 1];      /* mapa del menu: lo lee LVGL mientras esta abierto */

static void close_menu(void)
{
    if (s_overlay) lv_obj_delete_async(s_overlay);   /* se llama desde sus propios eventos */
    s_overlay = NULL;
}

static void variant_cb(lv_event_t *e)
{
    lv_obj_t *bm = lv_event_get_target(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(bm);
    const char *text = id == LV_BUTTONMATRIX_BUTTON_NONE ? NULL : lv_buttonmatrix_get_button_text(bm, id);
    lv_obj_t *ta = s_kb ? lv_keyboard_get_textarea(s_kb) : NULL;
    if (ta && text) lv_textarea_add_text(ta, text);
    close_menu();
}

static void outside_cb(lv_event_t *e)
{
    (void)e;
    close_menu();
}

static void open_menu(lv_obj_t *kb, const variants_t *v)
{
    close_menu();
    s_kb = kb;

    int count = 0;
    while (count < MAX_VARIANTS && v->variants[count]) {
        s_map[count] = v->variants[count];
        count++;
    }
    s_map[count] = "";

    lv_point_t p = { SCREEN_W / 2, 200 };
    lv_indev_t *indev = lv_indev_active();
    if (indev) lv_indev_get_point(indev, &p);

    int width = count * VARIANT_W;
    int x = p.x - width / 2;
    if (x < SCREEN_MARGIN) x = SCREEN_MARGIN;
    if (x + width > SCREEN_W - SCREEN_MARGIN) x = SCREEN_W - SCREEN_MARGIN - width;
    int y = p.y - VARIANT_LIFT;
    if (y < SCREEN_MARGIN) y = SCREEN_MARGIN;

    s_overlay = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_overlay);
    lv_obj_set_size(s_overlay, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(s_overlay, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_overlay, outside_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *bm = lv_buttonmatrix_create(s_overlay);
    lv_buttonmatrix_set_map(bm, s_map);
    lv_obj_set_pos(bm, x, y);
    lv_obj_set_size(bm, width, VARIANT_H);
    lv_obj_set_style_text_font(bm, VARIANT_FONT, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(bm, lv_color_hex(0x303030), 0);
    lv_obj_set_style_pad_all(bm, 4, 0);
    lv_obj_set_style_border_width(bm, 0, 0);
    lv_obj_set_style_shadow_width(bm, 12, 0);
    lv_obj_set_style_shadow_opa(bm, LV_OPA_40, 0);
    lv_obj_add_event_cb(bm, variant_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

/* Mantener presionada una tecla con variantes */
static void long_press_cb(lv_event_t *e)
{
    lv_obj_t *kb = lv_event_get_target(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(kb);
    if (id == LV_BUTTONMATRIX_BUTTON_NONE) return;
    const variants_t *v = find_variants(lv_buttonmatrix_get_button_text(kb, id));
    if (v) open_menu(kb, v);
}

void keyboard_es_apply(lv_obj_t *kb)
{
    if (!kb) return;
    lv_keyboard_set_map(kb, LV_KEYBOARD_MODE_TEXT_LOWER, MAP_LOWER, CTRL);
    lv_keyboard_set_map(kb, LV_KEYBOARD_MODE_TEXT_UPPER, MAP_UPPER, CTRL);
    lv_obj_set_style_text_font(kb, KEY_FONT, LV_PART_ITEMS);
    lv_obj_add_event_cb(kb, long_press_cb, LV_EVENT_LONG_PRESSED, NULL);
}
