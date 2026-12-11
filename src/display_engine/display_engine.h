/* display_engine.h - Display Engine header
 * =================================
 * PURPOSE: Header file for the Custom Display Engine module.
 *          Defines configuration constants and function prototypes.
 * NOTES:  Display configuration: 80x25 resolution, VGA-like color palette.
 * JOKE:   *header* - because every good display engine needs a header,
 *       (we couldn't think of a better joke, so here's a header. get it?
 *       It's both a file header and something that goes on top of a display.
 *       ...we'll stop now.)
 *
 * Configuration: DEFAULT_WIDTH 80, DEFAULT_HEIGHT 25,
 *                DEFAULT_BPP 4, color definitions (COLOR_BLACK, COLOR_WHITE).
 * Functions: display_engine_init, display_engine_set_mode,
 *            display_engine_put_pixel, display_engine_get_pixel,
 *            display_engine_clear, display_engine_fill_rect,
 *            display_engine_draw_hline, display_engine_draw_vline,
 *            display_engine_put_char, display_engine_puts,
 *            display_engine_set_cursor, display_engine_get_cursor,
 *            display_engine_swap_buffers, display_engine_render_window,
 *            display_engine_default.
 *
 * Philosophy: "Very basic" - same principle as vibefs 1's "very basic
 *             data correction", TWM's "very basic" window management,
 *             and the OS-wide "excluding the bin" design.
 *           - Display engine manages the framebuffer/output.
 *           - Does NOT interpret ELF binaries (shard's job).
 *           - Does NOT manage block allocation (vibefs 1's job).
 *           - Does NOT manage network packets (network stack's job).
 *           Separation of concerns! Each layer does one thing well.
 *
 *           Same as "EXT4 has no idea what an ELF binary is, same deal
 *           with VibeOS" - we just manage the buffer, we don't interpret
 *           the content.
 */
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