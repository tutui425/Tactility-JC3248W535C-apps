#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <tt_app.h>
#include <tt_lvgl_toolbar.h>
#define N 12
static lv_obj_t *cells[N][N], *score_label;
static int sx[100],sy[100],len=4,dx=1,dy=0,fx=7,fy=6,score=0;
static lv_timer_t *timer;
static bool alive=true;
static void paint(void){
 for(int y=0;y<N;y++) for(int x=0;x<N;x++) lv_obj_set_style_bg_color(cells[y][x],lv_color_hex(0x202a36),0);
 lv_obj_set_style_bg_color(cells[fy][fx],lv_color_hex(0xffc857),0);
 for(int i=0;i<len;i++) lv_obj_set_style_bg_color(cells[sy[i]][sx[i]],lv_color_hex(0x35b779),0);
 char b[32]; snprintf(b,sizeof(b),"Score: %d%s",score,alive?"":"  Game over"); lv_label_set_text(score_label,b);
}
static void tick(lv_timer_t*t){
 (void)t; if(!alive)return;
 int nx=sx[0]+dx,ny=sy[0]+dy;
 if(nx<0||ny<0||nx>=N||ny>=N){alive=false;paint();return;}
 for(int i=0;i<len;i++) if(sx[i]==nx&&sy[i]==ny){alive=false;paint();return;}
 for(int i=len;i>0;i--){sx[i]=sx[i-1];sy[i]=sy[i-1];}
 sx[0]=nx;sy[0]=ny;
 if(nx==fx&&ny==fy){if(len<98)len++;score+=10;fx=rand()%N;fy=rand()%N;}
 paint();
}
static void turn(lv_event_t*e){int d=(int)(intptr_t)lv_event_get_user_data(e);if(d==0&&dy!=1){dx=0;dy=-1;}if(d==1&&dy!=-1){dx=0;dy=1;}if(d==2&&dx!=1){dx=-1;dy=0;}if(d==3&&dx!=-1){dx=1;dy=0;}}
static void on_show(AppHandle app,void*data,lv_obj_t*parent){
 (void)data;lv_obj_t*tb=tt_lvgl_toolbar_create_for_app(parent,app);lv_obj_align(tb,LV_ALIGN_TOP_MID,0,0);
 score_label=lv_label_create(parent);lv_obj_align(score_label,LV_ALIGN_TOP_MID,0,42);
 int size=18,gap=2,ox=42,oy=70;
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){cells[y][x]=lv_obj_create(parent);lv_obj_set_size(cells[y][x],size,size);lv_obj_set_pos(cells[y][x],ox+x*(size+gap),oy+y*(size+gap));lv_obj_set_style_radius(cells[y][x],2,0);lv_obj_set_style_border_width(cells[y][x],0,0);}
 const char*names[]={"↑","↓","←","→"};int pos[][2]={{78,340},{126,340},{30,340},{174,340}};
 for(int i=0;i<4;i++){lv_obj_t*b=lv_btn_create(parent);lv_obj_set_size(b,42,34);lv_obj_set_pos(b,pos[i][0],pos[i][1]);lv_obj_add_event_cb(b,turn,LV_EVENT_CLICKED,(void*)(intptr_t)i);lv_obj_t*l=lv_label_create(b);lv_label_set_text(l,names[i]);lv_obj_center(l);}
 sx[0]=5;sy[0]=5;sx[1]=4;sy[1]=5;sx[2]=3;sy[2]=5;sx[3]=2;sy[3]=5;paint();timer=lv_timer_create(tick,350,NULL);(void)timer;
}
int main(int argc,char**argv){(void)argc;(void)argv;tt_app_register((AppRegistration){.onShow=on_show});return 0;}
