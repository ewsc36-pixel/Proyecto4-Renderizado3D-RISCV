#ifndef RENDERER_DISPLAY_H
#define RENDERER_DISPLAY_H
#include <stdint.h>
#include "render_contract.h"
#define OLED_BUFFER_SIZE 1024
extern uint8_t oled_buffer[OLED_BUFFER_SIZE];
void fb_clear(void);
void fb_set_pixel(int x,int y,int on);
void draw_line(int x0,int y0,int x1,int y1);
void draw_vertex_marker(int x,int y);
void mostrar_cubo(const RenderResult *result);
#endif
