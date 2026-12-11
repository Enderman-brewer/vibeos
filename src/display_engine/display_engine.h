/* display_engine.h - Display Engine header */
#ifndef DISPLAY_ENGINE_H
#define DISPLAY_ENGINE_H

#include <stdint.h>

/* Display configuration */
#define DEFAULT_WIDTH 80
#define DEFAULT_HEIGHT 25

/* Color definitions */
#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF

/* Function prototypes */
void display_engine_init(void);
void display_engine_set_mode(int width, int height, int bpp);
void display_engine_put_pixel(int x, int y, uint32_t color);
uint32_t display_engine_get_pixel(int x, int y);
void display_engine_clear(void);
void display_engine_fill_rect(int x, int y, int w, int h, uint32_t color);
void display_engine_draw_hline(int x, int y, int length, uint32_t color);
void display_engine_draw_vline(int x, int y, int length, uint32_t color);
void display_engine_put_char(char c, int x, int y, uint32_t fg_color, uint32_t bg_color);
void display_engine_puts(const char *s, int x, int y, uint32_t fg_color, uint32_t bg_color);
void display_engine_set_cursor(int x, int y);
void display_engine_get_cursor(int *x, int *y);
void display_engine_swap_buffers(void);
void display_engine_render_window(int x, int y, int w, int h, uint32_t border_color, uint32_t bg_color);
void display_engine_default(void);

#endif /* DISPLAY_ENGINE_H */