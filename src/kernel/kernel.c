/* kernel.c - Minimal kernel entry point
 * =================================
 * PURPOSE: Entry point for vibeOS kernel.
 *          Called after bootloader loads and jumps to this function.
 * NOTES:  Clears VGA screen, prints milestone messages (:3, :3c),
 *         provides serial output for debugging, then halts.
 * JOKE:   *kernel of truth* - get it? No? Neither do we.
 *
 * Inspired by minimal hobbyist OS kernels. Does not interpret ELF binaries
 * (same philosophy as EXT4 has no idea what an ELF binary is - same deal
 * with VibeOS). Binary format handling is a separate layer, provided by
 * tools like shard (Enderman-claude repo).
 */
#include <stdint.h>

/* VGA text mode buffer */
#define VGA_BUFFER 0xB8000

/* VGA constants */
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* Simple VGA putchar */
static void vga_putchar(char c, int x, int y, uint8_t color)
{
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) return;
    volatile char *vga = (volatile char *)VGA_BUFFER;
    int index = (y * VGA_WIDTH + x) * 2;
    vga[index] = c;
    vga[index + 1] = color;
}

/* Simple VGA puts */
static void vga_puts(const char *s, int x, int y, uint8_t color)
{
    int i = 0;
    while (s[i] != '\0') {
        vga_putchar(s[i], x + i, y, color);
        i++;
    }
}

/* Scroll VGA screen up one line */
static void vga_scroll(void)
{
    volatile char *vga = (volatile char *)VGA_BUFFER;
    /* Move all lines up */
    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            int src_idx = (y * VGA_WIDTH + x) * 2;
            int dst_idx = ((y - 1) * VGA_WIDTH + x) * 2;
            vga[dst_idx] = vga[src_idx];
            vga[dst_idx + 1] = vga[src_idx + 1];
        }
    }
    /* Clear last line */
    for (int x = 0; x < VGA_WIDTH; x++) {
        int idx = ((VGA_HEIGHT - 1) * VGA_WIDTH + x) * 2;
        vga[idx] = ' ';
        vga[idx + 1] = 0x0F;
    }
}

/* VGA putchar with auto-scroll */
void vga_putchar_scroll(char c, uint8_t color)
{
    static int cursor_x = 0;
    static int cursor_y = 0;

    vga_putchar(c, cursor_x, cursor_y, color);

    cursor_x++;
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= VGA_HEIGHT) {
            vga_scroll();
            cursor_y = VGA_HEIGHT - 1;
        }
    }
}

/* Print a string with auto-scroll */
void vga_puts_scroll(const char *s, uint8_t color)
{
    int i = 0;
    while (s[i] != '\0') {
        vga_putchar_scroll(s[i], color);
        i++;
    }
}

/* Print a single character at position */
void print_at(const char *s, int x, int y, uint8_t color)
{
    vga_puts(s, x, y, color);
}

/* Kernel main entry point */
void kernel_main(void)
{
    /* Clear screen */
    vga_puts_scroll("  vibeOS kernel starting...  ", 0x0F);

    /* :3 - milestone print (first major milestone) */
    vga_puts_scroll(":3", 0x0F);
    vga_puts_scroll("   ", 0x0F); /* space after */

    /* Output to serial port for headless debugging */
    /* serial_init(); */
    /* serial_puts("vibeOS kernel loaded\\r\\n"); */

    /* Print using improved VGA with scroll */
    vga_puts_scroll("kernel running   ", 0x0F);
    vga_puts_scroll("\\r\\n", 0x0F);
    vga_puts_scroll("  press Ctrl+A to exit  ", 0x0F);

    /* :3c - biggest milestone print (kernel fully operational) */
    vga_puts_scroll(":3c", 0x0F);
    vga_puts_scroll("   ", 0x0F); /* space after */

    /* Halt - wait for reset */
    for (;;) {
        __asm__("hlt");
    }
}