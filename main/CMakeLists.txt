# Interfaz exportada por EEZ Studio (main/ui)
file(GLOB_RECURSE EEZ_UI_SRCS
    "${CMAKE_CURRENT_SOURCE_DIR}/ui/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/ui/*.cpp")

# Fuentes con acentos (tools/gen_fonts.py): reemplazan a las Montserrat integradas de LVGL
file(GLOB FONT_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/fonts/*.c")

# Iconos de la web (tools/gen_icons.mjs)
file(GLOB ICON_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/icons/*.c")

idf_component_register(
    SRCS
        "main.c"
        "wifi_config.c"
        "sys_info.c"
        "panel_model.c"
        "panel_ui.c"
        "panel_keypad.c"
        "panel_cfg_general.c"
        "panel_cfg_lines.c"
        "panel_cfg_list.c"
        "panel_cfg_users.c"
        "panel_cfg_telegram.c"
        "panel_cfg_network.c"
        "panel_cfg_factory.c"
        "panel_splash.c"
        "keyboard_es.c"
        "i18n.c"
        "i18n_table.c"
        "i18n_eez.cpp"
        "panel_lang.c"
        "panel_cfg_reports.c"
        "panel_cfg_devices.c"
        "panel_qr.c"
        "display_config.c"
        "../components/waveshare_rgb_lcd_port.c"
        ${EEZ_UI_SRCS}
        ${FONT_SRCS}
        ${ICON_SRCS}
    INCLUDE_DIRS
        "."
        "ui"
        "../components")

target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-variable -Wno-unused-function
    "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/fonts/lv_fonts_decl.h"
    "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/i18n.h")
# El motor de EEZ Flow (eez-flow.cpp) genera warnings que ESP-IDF trata como error
set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/ui/eez-flow.cpp"
    PROPERTIES COMPILE_OPTIONS "-Wno-error;-w")

idf_build_get_property(build_components BUILD_COMPONENTS)
if("lvgl" IN_LIST build_components)
    idf_component_get_property(lvgl_lib lvgl COMPONENT_LIB)
elseif("lvgl__lvgl" IN_LIST build_components)
    idf_component_get_property(lvgl_lib lvgl__lvgl COMPONENT_LIB)
endif()

if(lvgl_lib)
    target_compile_options(${lvgl_lib} PRIVATE -Wno-format)
endif()
