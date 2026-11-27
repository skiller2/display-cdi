#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_LOGS = 2,
    SCREEN_ID_SYS_INFO = 3,
    SCREEN_ID_WIFI = 4,
    SCREEN_ID_CONFIG = 5,
    SCREEN_ID_GENERAL = 6,
    SCREEN_ID_LINES = 7,
    _SCREEN_ID_LAST = 7
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *logs;
    lv_obj_t *sys_info;
    lv_obj_t *wifi;
    lv_obj_t *config;
    lv_obj_t *general;
    lv_obj_t *lines;
    lv_obj_t *main_header;
    lv_obj_t *main_title;
    lv_obj_t *main_clock;
    lv_obj_t *st_autman_box;
    lv_obj_t *st_autman;
    lv_obj_t *btn_ack;
    lv_obj_t *obj0;
    lv_obj_t *btn_reset;
    lv_obj_t *obj1;
    lv_obj_t *btn_test;
    lv_obj_t *obj2;
    lv_obj_t *btn_config;
    lv_obj_t *obj3;
    lv_obj_t *bars_list;
    lv_obj_t *fault_conn;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *fault_time;
    lv_obj_t *fault_time_icon;
    lv_obj_t *fault_time_txt;
    lv_obj_t *obj6;
    lv_obj_t *logs_back;
    lv_obj_t *obj7;
    lv_obj_t *lista_logs;
    lv_obj_t *obj8;
    lv_obj_t *sys_card;
    lv_obj_t *sys_chip;
    lv_obj_t *sys_fw;
    lv_obj_t *sys_uptime;
    lv_obj_t *sys_reset;
    lv_obj_t *sys_heap;
    lv_obj_t *sys_mem;
    lv_obj_t *sys_lvgl;
    lv_obj_t *sys_flash;
    lv_obj_t *sys_cpu;
    lv_obj_t *sys_temp;
    lv_obj_t *sys_net;
    lv_obj_t *sys_time;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *sys_sep5;
    lv_obj_t *sys_sep6;
    lv_obj_t *sys_sep7;
    lv_obj_t *sys_sep8;
    lv_obj_t *sys_sep9;
    lv_obj_t *sys_sep10;
    lv_obj_t *sys_sep11;
    lv_obj_t *sys_back;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *wifi_ssid;
    lv_obj_t *obj16;
    lv_obj_t *wifi_pass;
    lv_obj_t *wifi_connect;
    lv_obj_t *obj17;
    lv_obj_t *wifi_scan;
    lv_obj_t *obj18;
    lv_obj_t *wifi_scan_spinner;
    lv_obj_t *wifi_scan_lbl;
    lv_obj_t *wifi_status;
    lv_obj_t *wifi_list;
    lv_obj_t *wifi_back;
    lv_obj_t *obj19;
    lv_obj_t *wifi_kb;
    lv_obj_t *wifi_show;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *cfg_wifi;
    lv_obj_t *obj22;
    lv_obj_t *obj23;
    lv_obj_t *cfg_sysinfo;
    lv_obj_t *obj24;
    lv_obj_t *obj25;
    lv_obj_t *cfg_logs;
    lv_obj_t *obj26;
    lv_obj_t *obj27;
    lv_obj_t *cfg_back;
    lv_obj_t *obj28;
    lv_obj_t *cfg_general;
    lv_obj_t *obj29;
    lv_obj_t *cfg_lines;
    lv_obj_t *obj30;
    lv_obj_t *obj31;
    lv_obj_t *gen_status;
    lv_obj_t *gen_save;
    lv_obj_t *obj32;
    lv_obj_t *gen_back;
    lv_obj_t *obj33;
    lv_obj_t *gen_form;
    lv_obj_t *obj34;
    lv_obj_t *gen_name;
    lv_obj_t *obj35;
    lv_obj_t *gen_manual;
    lv_obj_t *obj36;
    lv_obj_t *gen_extinguisher;
    lv_obj_t *obj37;
    lv_obj_t *gen_location;
    lv_obj_t *obj38;
    lv_obj_t *gen_urlcloud;
    lv_obj_t *gen_filter;
    lv_obj_t *gen_reles;
    lv_obj_t *gen_time;
    lv_obj_t *obj39;
    lv_obj_t *gen_lye;
    lv_obj_t *obj40;
    lv_obj_t *gen_notes;
    lv_obj_t *gen_info;
    lv_obj_t *gen_kb;
    lv_obj_t *obj41;
    lv_obj_t *ln_status;
    lv_obj_t *ln_save;
    lv_obj_t *obj42;
    lv_obj_t *ln_back;
    lv_obj_t *obj43;
    lv_obj_t *ln_form;
    lv_obj_t *ln_filter;
    lv_obj_t *obj44;
    lv_obj_t *ln_prev;
    lv_obj_t *obj45;
    lv_obj_t *ln_title;
    lv_obj_t *ln_next;
    lv_obj_t *obj46;
    lv_obj_t *ln_enable;
    lv_obj_t *ln_mode;
    lv_obj_t *obj47;
    lv_obj_t *ln_alias;
    lv_obj_t *obj48;
    lv_obj_t *ln_url;
    lv_obj_t *ln_kb;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_logs();
void tick_screen_logs();

void create_screen_sys_info();
void tick_screen_sys_info();

void create_screen_wifi();
void tick_screen_wifi();

void create_screen_config();
void tick_screen_config();

void create_screen_general();
void tick_screen_general();

void create_screen_lines();
void tick_screen_lines();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/