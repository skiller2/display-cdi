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
    SCREEN_ID_INPUTS = 8,
    SCREEN_ID_ROB_ZONES = 9,
    SCREEN_ID_OUTPUTS = 10,
    SCREEN_ID_USERS = 11,
    SCREEN_ID_TELEGRAM = 12,
    SCREEN_ID_NETWORK = 13,
    SCREEN_ID_SPLASH = 14,
    SCREEN_ID_REPORTS = 15,
    SCREEN_ID_WIRELESS_ZONES = 16,
    SCREEN_ID_DEVICES = 17,
    _SCREEN_ID_LAST = 17
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *logs;
    lv_obj_t *sys_info;
    lv_obj_t *wifi;
    lv_obj_t *config;
    lv_obj_t *general;
    lv_obj_t *lines;
    lv_obj_t *inputs;
    lv_obj_t *rob_zones;
    lv_obj_t *outputs;
    lv_obj_t *users;
    lv_obj_t *telegram;
    lv_obj_t *network;
    lv_obj_t *splash;
    lv_obj_t *reports;
    lv_obj_t *wireless_zones;
    lv_obj_t *devices;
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
    lv_obj_t *sys_scroll;
    lv_obj_t *obj9;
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
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *obj13;
    lv_obj_t *sys_sep5;
    lv_obj_t *sys_sep6;
    lv_obj_t *sys_sep7;
    lv_obj_t *sys_sep8;
    lv_obj_t *sys_sep9;
    lv_obj_t *sys_sep10;
    lv_obj_t *sys_sep11;
    lv_obj_t *obj14;
    lv_obj_t *ci_card;
    lv_obj_t *ci_install;
    lv_obj_t *ci_chip;
    lv_obj_t *ci_fw;
    lv_obj_t *ci_uptime;
    lv_obj_t *ci_reset;
    lv_obj_t *ci_heap;
    lv_obj_t *ci_mem;
    lv_obj_t *ci_net;
    lv_obj_t *ci_wifi;
    lv_obj_t *ci_time;
    lv_obj_t *ci_cpu;
    lv_obj_t *ci_status;
    lv_obj_t *ci_modules;
    lv_obj_t *ci_logs;
    lv_obj_t *obj15;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *ci_sep5;
    lv_obj_t *ci_sep6;
    lv_obj_t *ci_sep7;
    lv_obj_t *ci_sep8;
    lv_obj_t *obj19;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *obj22;
    lv_obj_t *obj23;
    lv_obj_t *sys_back;
    lv_obj_t *obj24;
    lv_obj_t *obj25;
    lv_obj_t *obj26;
    lv_obj_t *wifi_ssid;
    lv_obj_t *obj27;
    lv_obj_t *wifi_pass;
    lv_obj_t *wifi_connect;
    lv_obj_t *obj28;
    lv_obj_t *wifi_scan;
    lv_obj_t *obj29;
    lv_obj_t *wifi_scan_spinner;
    lv_obj_t *wifi_scan_lbl;
    lv_obj_t *wifi_status;
    lv_obj_t *wifi_list;
    lv_obj_t *wifi_back;
    lv_obj_t *obj30;
    lv_obj_t *wifi_kb;
    lv_obj_t *wifi_show;
    lv_obj_t *obj31;
    lv_obj_t *obj32;
    lv_obj_t *cfg_back;
    lv_obj_t *obj33;
    lv_obj_t *obj34;
    lv_obj_t *obj35;
    lv_obj_t *cfg_general;
    lv_obj_t *obj36;
    lv_obj_t *cfg_lines;
    lv_obj_t *obj37;
    lv_obj_t *cfg_inputs;
    lv_obj_t *obj38;
    lv_obj_t *cfg_outputs;
    lv_obj_t *obj39;
    lv_obj_t *cfg_zones;
    lv_obj_t *obj40;
    lv_obj_t *cfg_users;
    lv_obj_t *obj41;
    lv_obj_t *cfg_wzones;
    lv_obj_t *obj42;
    lv_obj_t *cfg_devices;
    lv_obj_t *obj43;
    lv_obj_t *cfg_network;
    lv_obj_t *obj44;
    lv_obj_t *cfg_telegram;
    lv_obj_t *obj45;
    lv_obj_t *cfg_reports;
    lv_obj_t *obj46;
    lv_obj_t *cfg_factory;
    lv_obj_t *obj47;
    lv_obj_t *cfg_wifi;
    lv_obj_t *obj48;
    lv_obj_t *cfg_sysinfo;
    lv_obj_t *obj49;
    lv_obj_t *cfg_logs;
    lv_obj_t *obj50;
    lv_obj_t *cfg_lang;
    lv_obj_t *obj51;
    lv_obj_t *fa_panel;
    lv_obj_t *fa_q1;
    lv_obj_t *fa_q2;
    lv_obj_t *fa_q3;
    lv_obj_t *fa_status;
    lv_obj_t *fa_no;
    lv_obj_t *obj52;
    lv_obj_t *fa_yes;
    lv_obj_t *obj53;
    lv_obj_t *fa_spinner;
    lv_obj_t *fa_tick;
    lv_obj_t *lang_panel;
    lv_obj_t *obj54;
    lv_obj_t *obj55;
    lv_obj_t *lang_es;
    lv_obj_t *obj56;
    lv_obj_t *lang_en;
    lv_obj_t *obj57;
    lv_obj_t *lang_pt;
    lv_obj_t *obj58;
    lv_obj_t *lang_it;
    lv_obj_t *obj59;
    lv_obj_t *lang_cancel;
    lv_obj_t *obj60;
    lv_obj_t *obj61;
    lv_obj_t *gen_status;
    lv_obj_t *gen_save;
    lv_obj_t *obj62;
    lv_obj_t *gen_back;
    lv_obj_t *obj63;
    lv_obj_t *gen_form;
    lv_obj_t *obj64;
    lv_obj_t *gen_name;
    lv_obj_t *obj65;
    lv_obj_t *gen_manual;
    lv_obj_t *obj66;
    lv_obj_t *gen_extinguisher;
    lv_obj_t *obj67;
    lv_obj_t *gen_location;
    lv_obj_t *obj68;
    lv_obj_t *gen_urlcloud;
    lv_obj_t *gen_filter;
    lv_obj_t *gen_reles;
    lv_obj_t *gen_time;
    lv_obj_t *obj69;
    lv_obj_t *gen_lye;
    lv_obj_t *obj70;
    lv_obj_t *gen_notes;
    lv_obj_t *gen_info;
    lv_obj_t *gen_kb;
    lv_obj_t *obj71;
    lv_obj_t *ln_status;
    lv_obj_t *ln_save;
    lv_obj_t *obj72;
    lv_obj_t *ln_back;
    lv_obj_t *obj73;
    lv_obj_t *ln_form;
    lv_obj_t *ln_filter;
    lv_obj_t *obj74;
    lv_obj_t *ln_prev;
    lv_obj_t *obj75;
    lv_obj_t *ln_title;
    lv_obj_t *ln_next;
    lv_obj_t *obj76;
    lv_obj_t *ln_enable;
    lv_obj_t *ln_mode;
    lv_obj_t *obj77;
    lv_obj_t *ln_alias;
    lv_obj_t *obj78;
    lv_obj_t *ln_url;
    lv_obj_t *ln_kb;
    lv_obj_t *obj79;
    lv_obj_t *in_status;
    lv_obj_t *in_save;
    lv_obj_t *obj80;
    lv_obj_t *in_back;
    lv_obj_t *obj81;
    lv_obj_t *in_form;
    lv_obj_t *in_prev;
    lv_obj_t *obj82;
    lv_obj_t *in_title;
    lv_obj_t *in_next;
    lv_obj_t *obj83;
    lv_obj_t *in_enable;
    lv_obj_t *obj84;
    lv_obj_t *in_alias;
    lv_obj_t *obj85;
    lv_obj_t *in_type;
    lv_obj_t *in_zone_label;
    lv_obj_t *in_zone;
    lv_obj_t *obj86;
    lv_obj_t *in_url;
    lv_obj_t *in_kb;
    lv_obj_t *obj87;
    lv_obj_t *rz_status;
    lv_obj_t *rz_save;
    lv_obj_t *obj88;
    lv_obj_t *rz_back;
    lv_obj_t *obj89;
    lv_obj_t *rz_form;
    lv_obj_t *rz_prev;
    lv_obj_t *obj90;
    lv_obj_t *rz_title;
    lv_obj_t *rz_next;
    lv_obj_t *obj91;
    lv_obj_t *rz_enable;
    lv_obj_t *obj92;
    lv_obj_t *rz_alias;
    lv_obj_t *obj93;
    lv_obj_t *rz_devices;
    lv_obj_t *obj94;
    lv_obj_t *rz_url;
    lv_obj_t *rz_kb;
    lv_obj_t *obj95;
    lv_obj_t *ot_status;
    lv_obj_t *ot_save;
    lv_obj_t *obj96;
    lv_obj_t *ot_back;
    lv_obj_t *obj97;
    lv_obj_t *ot_form;
    lv_obj_t *ot_prev;
    lv_obj_t *obj98;
    lv_obj_t *ot_title;
    lv_obj_t *ot_next;
    lv_obj_t *obj99;
    lv_obj_t *ot_enable;
    lv_obj_t *obj100;
    lv_obj_t *ot_alias;
    lv_obj_t *obj101;
    lv_obj_t *ot_ton;
    lv_obj_t *obj102;
    lv_obj_t *ot_toff;
    lv_obj_t *ot_seq;
    lv_obj_t *obj103;
    lv_obj_t *ot_seq_ton;
    lv_obj_t *obj104;
    lv_obj_t *ot_seq_toff;
    lv_obj_t *obj105;
    lv_obj_t *ot_seq_reps;
    lv_obj_t *ot_kb;
    lv_obj_t *obj106;
    lv_obj_t *us_status;
    lv_obj_t *us_save;
    lv_obj_t *obj107;
    lv_obj_t *us_back;
    lv_obj_t *obj108;
    lv_obj_t *us_form;
    lv_obj_t *us_prev;
    lv_obj_t *obj109;
    lv_obj_t *us_title;
    lv_obj_t *us_next;
    lv_obj_t *obj110;
    lv_obj_t *obj111;
    lv_obj_t *us_name;
    lv_obj_t *obj112;
    lv_obj_t *us_level;
    lv_obj_t *obj113;
    lv_obj_t *us_code;
    lv_obj_t *us_show;
    lv_obj_t *us_add;
    lv_obj_t *obj114;
    lv_obj_t *us_del;
    lv_obj_t *obj115;
    lv_obj_t *us_kb;
    lv_obj_t *obj116;
    lv_obj_t *tg_status;
    lv_obj_t *tg_save;
    lv_obj_t *obj117;
    lv_obj_t *tg_back;
    lv_obj_t *obj118;
    lv_obj_t *tg_form;
    lv_obj_t *tg_enable;
    lv_obj_t *tg_show;
    lv_obj_t *obj119;
    lv_obj_t *tg_token;
    lv_obj_t *obj120;
    lv_obj_t *tg_chat;
    lv_obj_t *tg_kb;
    lv_obj_t *obj121;
    lv_obj_t *nw_status;
    lv_obj_t *nw_save;
    lv_obj_t *obj122;
    lv_obj_t *nw_back;
    lv_obj_t *obj123;
    lv_obj_t *nw_form;
    lv_obj_t *obj124;
    lv_obj_t *nw_show;
    lv_obj_t *obj125;
    lv_obj_t *nw_sta_ssid;
    lv_obj_t *obj126;
    lv_obj_t *nw_sta_pass;
    lv_obj_t *obj127;
    lv_obj_t *nw_ap_enable;
    lv_obj_t *obj128;
    lv_obj_t *nw_ap_ssid;
    lv_obj_t *obj129;
    lv_obj_t *nw_ap_pass;
    lv_obj_t *obj130;
    lv_obj_t *nw_ap_auth;
    lv_obj_t *nw_kb;
    lv_obj_t *sp_logo;
    lv_obj_t *obj131;
    lv_obj_t *sp_bar;
    lv_obj_t *sp_bar_fill;
    lv_obj_t *sp_status;
    lv_obj_t *obj132;
    lv_obj_t *rp_status;
    lv_obj_t *rp_newer;
    lv_obj_t *obj133;
    lv_obj_t *rp_older;
    lv_obj_t *obj134;
    lv_obj_t *rp_refresh;
    lv_obj_t *obj135;
    lv_obj_t *rp_back;
    lv_obj_t *obj136;
    lv_obj_t *rp_header;
    lv_obj_t *obj137;
    lv_obj_t *obj138;
    lv_obj_t *obj139;
    lv_obj_t *rp_table;
    lv_obj_t *obj140;
    lv_obj_t *wz_status;
    lv_obj_t *wz_save;
    lv_obj_t *obj141;
    lv_obj_t *wz_back;
    lv_obj_t *obj142;
    lv_obj_t *wz_form;
    lv_obj_t *wz_prev;
    lv_obj_t *obj143;
    lv_obj_t *wz_title;
    lv_obj_t *wz_next;
    lv_obj_t *obj144;
    lv_obj_t *wz_enable;
    lv_obj_t *obj145;
    lv_obj_t *wz_alias;
    lv_obj_t *obj146;
    lv_obj_t *wz_devices;
    lv_obj_t *obj147;
    lv_obj_t *wz_url;
    lv_obj_t *wz_kb;
    lv_obj_t *obj148;
    lv_obj_t *wd_status;
    lv_obj_t *wd_pair;
    lv_obj_t *obj149;
    lv_obj_t *wd_refresh;
    lv_obj_t *obj150;
    lv_obj_t *wd_back;
    lv_obj_t *obj151;
    lv_obj_t *wd_header;
    lv_obj_t *obj152;
    lv_obj_t *obj153;
    lv_obj_t *obj154;
    lv_obj_t *obj155;
    lv_obj_t *obj156;
    lv_obj_t *wd_table;
    lv_obj_t *wd_panel;
    lv_obj_t *wd_panel_title;
    lv_obj_t *wd_enable;
    lv_obj_t *obj157;
    lv_obj_t *wd_name;
    lv_obj_t *obj158;
    lv_obj_t *wd_mac;
    lv_obj_t *obj159;
    lv_obj_t *wd_type;
    lv_obj_t *obj160;
    lv_obj_t *wd_zone;
    lv_obj_t *wd_save;
    lv_obj_t *obj161;
    lv_obj_t *wd_delete;
    lv_obj_t *obj162;
    lv_obj_t *wd_cancel;
    lv_obj_t *obj163;
    lv_obj_t *wd_kb;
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

void create_screen_inputs();
void tick_screen_inputs();

void create_screen_rob_zones();
void tick_screen_rob_zones();

void create_screen_outputs();
void tick_screen_outputs();

void create_screen_users();
void tick_screen_users();

void create_screen_telegram();
void tick_screen_telegram();

void create_screen_network();
void tick_screen_network();

void create_screen_splash();
void tick_screen_splash();

void create_screen_reports();
void tick_screen_reports();

void create_screen_wireless_zones();
void tick_screen_wireless_zones();

void create_screen_devices();
void tick_screen_devices();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/