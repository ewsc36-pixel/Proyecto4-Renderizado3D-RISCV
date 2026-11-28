#include "renderer_display.h"
#include <stdlib.h>
#include <string.h>
uint8_t oled_buffer[OLED_BUFFER_SIZE];
static const uint8_t EDGES[12][2]={
 {0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7}
};
void fb_clear(void){memset(oled_buffer,0,OLED_BUFFER_SIZE);}
/* SSD1306: cada byte agrupa 8 filas de una misma columna. */
void fb_set_pixel(int x,int y,int on){
 if(x<0 || x>=SCREEN_WIDTH || y<0 || y>=SCREEN_HEIGHT)return;
 int index=x+(y/8)*SCREEN_WIDTH;
 uint8_t mask=(uint8_t)(1u<<(y%8));
 if(on)oled_buffer[index]|=mask;else oled_buffer[index]&=(uint8_t)~mask;
}
void draw_line(int x0,int y0,int x1,int y1){
 int dx=abs(x1-x0),sx=x0<x1?1:-1;
 int dy=-abs(y1-y0),sy=y0<y1?1:-1;
 int err=dx+dy;
 for(;;){
   fb_set_pixel(x0,y0,1);
   if(x0==x1 && y0==y1)break;
   int e2=2*err;
   if(e2>=dy){err+=dy;x0+=sx;}
   if(e2<=dx){err+=dx;y0+=sy;}
 }
}
void draw_vertex_marker(int x,int y){
 fb_set_pixel(x,y,1);
 fb_set_pixel(x-1,y,1);fb_set_pixel(x+1,y,1);
 fb_set_pixel(x,y-1,1);fb_set_pixel(x,y+1,1);
}
void mostrar_cubo(const RenderResult *r){
 fb_clear();
 if(!r)return;
 for(int i=0;i<CUBE_EDGE_COUNT;i++){
   uint8_t a=EDGES[i][0],b=EDGES[i][1];
   if(!r->points[a].valid||!r->points[b].valid)continue;
   draw_line((int)r->points[a].x,(int)r->points[a].y,
             (int)r->points[b].x,(int)r->points[b].y);
 }
 for(int i=0;i<CUBE_VERTEX_COUNT;i++){
  if(r->points[i].valid)draw_vertex_marker((int)r->points[i].x,(int)r->points[i].y);
 }
}
