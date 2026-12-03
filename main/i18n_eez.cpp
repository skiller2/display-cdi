// Puente C -> C++: el idioma de los textos de EEZ es eez::flow::g_selectedLanguage
// (indice de idioma del proyecto: es = 0, en = 1, pt = 2, it = 3).
namespace eez {
namespace flow {
extern int g_selectedLanguage;
}
}

extern "C" void i18n_eez_set_language(int index)
{
    eez::flow::g_selectedLanguage = index;
}
