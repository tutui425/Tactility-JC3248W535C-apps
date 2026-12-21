#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <tt_app.h>
#include <tt_lvgl_toolbar.h>

static lv_obj_t *display;
static double stored = 0.0;
static char pending = 0;
static bool fresh = true;

static void refresh(const char *s) { lv_label_set_text(display, s); }
static double current(void) { const char *s=lv_label_get_text(display); return strtod(s ? s : "0", NULL); }

static void button_event(lv_event_t *e) {
    const char *key=(const char *)lv_event_get_user_data(e);
    if (!key) return;
    if (strlen(key)==1 && key[0]>='0' && key[0]<='9') {
        char buf[32]; const char *old=lv_label_get_text(display);
        if (fresh || !old) snprintf(buf,sizeof(buf),"%s",key);
        else if (strlen(old)<16) snprintf(buf,sizeof(buf),"%s%s",old,key);
        else return;
        refresh(buf); fresh=false; return;
    }
    if (!strcmp(key,"C")) { stored=0; pending=0; fresh=true; refresh("0"); return; }
    if (!strcmp(key,"=")) {
        double rhs=current(), result=rhs;
        if (pending=='+') result=stored+rhs;
        else if (pending=='-') result=stored-rhs;
        else if (pending=='*') result=stored*rhs;
        else if (pending=='/') { if (rhs==0) { refresh("Error"); fresh=true; pending=0; return; } result=stored/rhs; }
        char buf[32]; snprintf(buf,sizeof(buf),"%.8g",result); refresh(buf); pending=0; fresh=true; return;
    }
    if (strlen(key)==1 && strchr("+-*/",key[0])) { stored=current(); pending=key[0]; fresh=true; }
}
static void add_button(lv_obj_t *parent,const char *label,int x,int y,int w,int h) {
    lv_obj_t *b=lv_btn_create(parent); lv_obj_set_size(b,w,h); lv_obj_set_pos(b,x,y);
    lv_obj_add_event_cb(b,button_event,LV_EVENT_CLICKED,(void*)label);
    lv_obj_t *l=lv_label_create(b); lv_label_set_text(l,label); lv_obj_center(l);
}
static void on_show(AppHandle app,void *data,lv_obj_t *parent) {
    (void)data; lv_obj_t *tb=tt_lvgl_toolbar_create_for_app(parent,app); lv_obj_align(tb,LV_ALIGN_TOP_MID,0,0);
    display=lv_label_create(parent); lv_label_set_text(display,"0"); lv_obj_set_width(display,210);
    lv_obj_set_style_text_align(display,LV_TEXT_ALIGN_RIGHT,0); lv_obj_align(display,LV_ALIGN_TOP_RIGHT,-12,48);
    const char *keys[4][4]={{"7","8","9","/"},{"4","5","6","*"},{"1","2","3","-"},{"C","0","=","+"}};
    for(int r=0;r<4;r++) for(int c=0;c<4;c++) add_button(parent,keys[r][c],12+c*76,88+r*54,68,46);
}
int main(int argc,char **argv){(void)argc;(void)argv; tt_app_register((AppRegistration){.onShow=on_show}); return 0;}
