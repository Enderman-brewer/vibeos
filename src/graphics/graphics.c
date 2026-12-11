/* graphics.c - VGA text mode driver
 * =================================
 * PURPOSE: VGA text mode driver for vibeOS (80x25, color support).
 *          Provides screen clearing, character printing, and color support.
 * NOTES:  Buffer located at VGA memory address 0xB8000.
 *         Supports 80 columns x 25 rows with 16 colors.
 * JOKE:   *graphic* - because it's not a graphic novel, it's just text.
 *       (We spent hours making pixels look perfect. For text.)
 *
 * Functions: graphics_init(), graphics_putchar(), graphics_puts(),
 *            graphics_print(). Uses VGA buffer at 0xB8000.
 * Philosophy: Same OS-wide principle - output is output.
 *           Whether VGA text or serial bytes, it's all just data
 *           moving from point A to point B. No ELF binaries here.
 */
#include <stdint.h>

/* VGA text mode buffer - 80 columns x 25 rows */
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* VGA buffer location */
static volatile uint16_t *vga_buffer = (volatile uint16_t *)0xB8000;

/* VGA color constants */
#define VGA_COLOR_BLACK   0
#define VGA_COLOR_BLUE    1
#define VGA_COLOR_GREEN   2
#define VGA_COLOR_CYAN    3
#define VGA_COLOR_RED     4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN   6
#define VGA_COLOR_LIGHT_GRAY 7
#define VGA_COLOR_DARK_GRAY 8
#define VGA_COLOR_LIGHT_BLUE 9
#define VGA_COLOR_LIGHT_GREEN 10
#define VGA_COLOR_LIGHT_CYAN 11
#define VGA_COLOR_LIGHT_RED 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN 14
#define VGA_COLOR_WHITE   15

/* VGA color attribute byte */
static inline uint8_t vga_color(enum vga_color fg, enum vga_color bg)
{
    return fg | bg << 4;
}

/* VGA entry - create a VGA character entry */
static inline uint16_t vga_entry(unsigned char ch, uint8_t color)
{
    return (uint16_t)ch | (uint16_t)color << 8;
}

/* Initialize VGA text mode */
void graphics_init(void)
{
    /* Clear the screen */
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            int index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK));
        }
    }
}

/* Put a single character at cursor position */
void graphics_putchar(char c, int x, int y, uint8_t color)
{
    if (x < 0) x = 0;
    if (x >= VGA_WIDTH) x = VGA_WIDTH - 1;
    if (y < 0) y = 0;
    if (y >= VGA_HEIGHT) y = VGA_HEIGHT - 1;

    int index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_entry(c, color);
}

/* Print a string at position */
void graphics_puts(const char *s, int x, int y, uint8_t color)
{
    int i = 0;
    while (s[i] != '\0') {
        graphics_putchar(s[i], x + i, y, color);
        i++;
    }
}

/* Default: print at position 0,0 with light gray on black */
void graphics_print(const char *s)
{
    graphics_puts(s, 0, 0, vga_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK));
}