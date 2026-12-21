#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <tt_app.h>
#include <tt_lvgl_toolbar.h>
#define SIDE 4
static int board[SIDE][SIDE];static lv_obj_t*tiles[SIDE][SIDE];static lv_obj_t*status;
static void draw(void){char b[24];for(int y=0;y<SIDE;y++)for(int x=0;x<SIDE;x++){if(board[y][x])snprintf(b,sizeof(b),"%d",board[y][x]);else b[0]=0;lv_label_set_text(tiles[y][x],b);} }
static void spawn(void){int empty[16][2],n=0;for(int y=0;y<4;y++)for(int x=0;x<4;x++)if(!board[y][x]){empty[n][0]=y;empty[n++][1]=x;}if(n){int k=rand()%n;board[empty[k][0]][empty[k][1]]=(rand()%10==0)?4:2;}}
static void move(int dir){bool changed=false;for(int line=0;line<4;line++){int v[4]={0},n=0;for(int i=0;i<4;i++){int y=dir<2?(dir==0?i:3-i):line,x=dir<2?line:(dir==2?i:3-i);if(board[y][x])v[n++]=board[y][x];}for(int i=0;i<n-1;i++)if(v[i]==v[i+1]){v[i]*=2;for(int j=i+1;j<n-1;j++)v[j]=v[j+1];v[--n]=0;}for(int i=0;i<4;i++){int y=dir<2?line:(dir==2?i:3-i),x=dir<2?(dir==0?i:3-i):line;int z=i<n?v[i]:0;if(board[y][x]!=z)changed=true;board[y][x]=z;}}if(changed)spawn();draw();}
static void key_event(lv_event_t*e){move((int)(intptr_t)lv_event_get_user_data(e));}
static void on_show(AppHandle app,void*data,lv_obj_t*parent){(void)data;lv_obj_t*tb=tt_lvgl_toolbar_create_for_app(parent,app);lv_obj_align(tb,LV_ALIGN_TOP_MID,0,0);status=lv_label_create(parent);lv_label_set_text(status,"2048 - use the arrows");lv_obj_align(status,LV_ALIGN_TOP_MID,0,42);for(int y=0;y<4;y++)for(int x=0;x<4;x++){lv_obj_t*b=lv_btn_create(parent);lv_obj_set_size(b,62,56);lv_obj_set_pos(b,38+x*66,78+y*60);tiles[y][x]=lv_label_create(b);lv_obj_center(tiles[y][x]);}const char*names[]={"↑","↓","←","→"};int px[]={82,126,38,170},py[]={326,326,326,326};for(int i=0;i<4;i++){lv_obj_t*b=lv_btn_create(parent);lv_obj_set_size(b,40,32);lv_obj_set_pos(b,px[i],py[i]);lv_obj_add_event_cb(b,key_event,LV_EVENT_CLICKED,(void*)(intptr_t)i);lv_obj_t*l=lv_label_create(b);lv_label_set_text(l,names[i]);lv_obj_center(l);}spawn();spawn();draw();}
int main(int argc,char**argv){(void)argc;(void)argv;tt_app_register((AppRegistration){.onShow=on_show});return 0;}
