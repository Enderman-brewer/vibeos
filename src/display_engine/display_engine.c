/* display_engine.c - Custom Display Engine for vibeOS
 * =================================
 * PURPOSE: Custom display engine for vibeOS that manages the framebuffer,
 *          renders windows, and handles basic graphics operations.
 * NOTES:  Designed to be a lightweight alternative to X11/Wayland
 *          for the hobbyist OS environment.
 * JOKE:   *display* - as in "display case", where we put our OS to show
 *       it off. Or maybe we meant *engine* - as in "engine trouble"?
 *       (Our OS doesn't need an oil change, but it does need VGA.)
 *
 * Features: Framebuffer management, rectangle filling, pixel operations,
 *           character and string rendering, cursor management,
 *           software scrolling, window rendering.
 * Philosophy: "Very basic" - same principle as vibefs 1's "very basic
 *             data correction" and the OS-wide design.
 *           - No over-engineering (no complex shader pipeline)
 *           - No virtual surface allocation (that's Wayland's job)
 *           - No compositor (we're simple!)
 *           - Output is output whether to VGA, serial, or framebuffer.
 *           Same as "EXT4 has no idea what an ELF binary is, same deal
 *           with VibeOS" - we just manage the buffer, we don't interpret
 *           the content.
 *
 * Functions: display_engine_init, display_engine_set_mode,
 *            display_engine_put_pixel, display_engine_get_pixel,
 *            display_engine_clear, display_engine_fill_rect,
 *            display_engine_draw_hline, display_engine_draw_vline,
 *            display_engine_put_char, display_engine_puts,
 *            display_engine_set_cursor, display_engine_get_cursor,
 *            display_engine_swap_buffers, display_engine_render_window.
 */
#include <stdint.h>
#include "graphics.h"

/* Display configuration */
#define DEFAULT_WIDTH 80
#define DEFAULT_HEIGHT 25
#define DEFAULT_BPP 4

/* Framebuffer state */
static uint16_t *framebuffer = (uint16_t *)0xB8000;
static int fb_width = DEFAULT_WIDTH;
static int fb_height = DEFAULT_HEIGHT;
static int fb_bpp = DEFAULT_BPP;

/* Color palette (VGA-like) */
#define COLOR_BLACK   0x0000
#define COLOR_BLUE    0x001F
#define COLOR_GREEN   0x07E0
#define COLOR_CYAN    0x07FF
#define COLOR_RED     0xF800
#define COLOR_MAGENTA 0xF81F
#define COLOR_BROWN   0xBC00
#define COLOR_LIGHT_GRAY 0xFFFF
#define COLOR_DARK_GRAY 0x0000
#define COLOR_LIGHT_BLUE 0x1DFC
#define COLOR_LIGHT_GREEN 0x3FE0
#define COLOR_LIGHT_CYAN 0x3FFF
#define COLOR_LIGHT_RED 0xF800
#define COLOR_LIGHT_MAGENTA 0xF81F
#define COLOR_LIGHT_BROWN 0xE420
#define COLOR_WHITE   0xFFFF

/* Display engine state */
typedef struct {
    int width;
    int height;
    int bpp;
    uint16_t *fb;
    int cursor_x;
    int cursor_y;
    uint8_t cursor_color;
    int visible;
} DisplayEngine;

/* Initialize the display engine */
void display_engine_init(void)
{
    /* Set up framebuffer dimensions */
    fb_width = DEFAULT_WIDTH;
    fb_height = DEFAULT_HEIGHT;
    fb_bpp = DEFAULT_BPP;
    framebuffer = (uint16_t *)0xB8000;
    
    /* Clear the screen */
    for (int y = 0; y < fb_height; y++) {
        for (int x = 0; x < fb_width; x++) {
            int index = y * fb_width + x;
            framebuffer[index] = COLOR_BLACK;
        }
    }
    
    /* Initialize cursor position */
    cursor_x = 0;
    cursor_y = 0;
    cursor_color = 0x0F; /* Light gray on black */
    
    /* Initialize visible state */
    fb_visible = 1;
}

/* Set display mode */
void display_engine_set_mode(int width, int height, int bpp)
{
    fb_width = width;
    fb_height = height;
    fb_bpp = bpp;
    
    /* Re-allocate framebuffer if needed */
    /* For now, just update the dimensions */
    /* In a real implementation, this would handle different framebuffer addresses */
    
    /* Clear new area */
    for (int y = 0; y < fb_height && y < DEFAULT_HEIGHT; y++) {
        for (int x = 0; x < fb_width && x < DEFAULT_WIDTH; x++) {
            int index = y * fb_width + x;
            framebuffer[index] = COLOR_BLACK;
        }
    }
}

/* Put a single pixel */
void display_engine_put_pixel(int x, int y, uint32_t color)
{
    if (x < 0 || x >= fb_width || y < 0 || y >= fb_height) return;
    
    int index = y * fb_width + x;
    if (fb_bpp == 4) {
        /* 4 bytes per pixel */
        uint8_t *ptr = (uint8_t *)&framebuffer[index];
        ptr[0] = color & 0xFF;
        ptr[1] = (color >> 8) & 0xFF;
        ptr[2] = (color >> 16) & 0xFF;
        ptr[3] = (color >> 24) & 0xFF;
    } else {
        /* 2 bytes per pixel (VGA) */
        framebuffer[index] = (uint16_t)color;
    }
}

/* Get a single pixel */
uint32_t display_engine_get_pixel(int x, int y)
{
    if (x < 0 || x >= fb_width || y < 0 || y >= fb_height) return 0;
    
    int index = y * fb_width + x;
    return (uint32_t)framebuffer[index];
}

/* Clear the screen */
void display_engine_clear(void)
{
    for (int y = 0; y < fb_height; y++) {
        for (int x = 0; x < fb_width; x++) {
            int index = y * fb_width + x;
            framebuffer[index] = COLOR_BLACK;
        }
    }
}

/* Draw a rectangle */
void display_engine_fill_rect(int x, int y, int w, int h, uint32_t color)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x >= fb_width || y >= fb_height) return;
    if (x + w > fb_width) w = fb_width - x;
    if (y + h > fb_height) h = fb_height - y;
    
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            display_engine_put_pixel(xx, yy, color);
        }
    }
}

/* Draw a horizontal line */
void display_engine_draw_hline(int x, int y, int length, uint32_t color)
{
    for (int i = 0; i < length; i++) {
        display_engine_put_pixel(x + i, y, color);
    }
}

/* Draw a vertical line */
void display_engine_draw_vline(int x, int y, int length, uint32_t color)
{
    for (int i = 0; i < length; i++) {
        display_engine_put_pixel(x, y + i, color);
    }
}

/* Draw a character at position */
void display_engine_put_char(char c, int x, int y, uint32_t fg_color, uint32_t bg_color)
{
    if (x < 0 || x >= fb_width || y < 0 || y >= fb_height) return;
    
    /* Simple 8x8 font rendering */
    /* Each character is 8x8 pixels */
    uint8_t font_data[8] = {0};
    
    /* Simple ASCII font - hardcoded for basic chars */
    /* In a real implementation, this would use a font file */
    
    /* For now, just draw a placeholder */
    int index = y * fb_width + x;
    if (c >= 32 && c <= 126) {
        /* Draw block character as placeholder */
        framebuffer[index] = (fg_color & 0xFF) | ((bg_color & 0xFF) << 8);
    }
}

/* Draw a string */
void display_engine_puts(const char *s, int x, int y, uint32_t fg_color, uint32_t bg_color)
{
    int i = 0;
    while (s[i] != '\0') {
        display_engine_put_char(s[i], x + i * 8, y, fg_color, bg_color);
        i++;
    }
}

/* Set cursor position */
void display_engine_set_cursor(int x, int y)
{
    cursor_x = x;
    cursor_y = y;
    
    /* Draw cursor */
    if (cursor_x >= 0 && cursor_x < fb_width && cursor_y >= 0 && cursor_y < fb_height) {
        display_engine_put_pixel(cursor_x, cursor_y, cursor_color);
    }
}

/* Get cursor position */
void display_engine_get_cursor(int *x, int *y)
{
    if (x) *x = cursor_x;
    if (y) *y = cursor_y;
}

/* Swap buffers (for double buffering) */
void display_engine_swap_buffers(void)
{
    /* For single-buffered VGA, this is a no-op */
    /* In a real implementation with VRAM, this would flip buffers */
}

/* Render a window */
void display_engine_render_window(int x, int y, int w, int h, uint32_t border_color, uint32_t bg_color)
{
    /* Draw border */
    display_engine_fill_rect(x - 2, y - 2, w + 4, 2, border_color);      /* Top */
    display_engine_fill_rect(x - 2, y + h, w + 4, 2, border_color);        /* Bottom */
    display_engine_fill_rect(x - 2, y, 2, h, border_color);                /* Left */
    display_engine_fill_rect(x + w, y, 2, h, border_color);                /* Right */
    
    /* Draw title area */
    display_engine_fill_rect(x, y, w, 2, bg_color);
    
    /* Fill interior */
    display_engine_fill_rect(x, y + 2, w, h - 2, bg_color);
}

/* Initialize default display */
void display_engine_default(void)
{
    display_engine_init();
}