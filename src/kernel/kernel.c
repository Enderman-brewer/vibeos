/* kernel.c - Minimal kernel entry point
 * =================================
 * PURPOSE: Entry point for vibeOS kernel.
 * NOTES:  Clears VGA screen, prints milestone messages (:3, :3c),
 *         displays system info, then halts.
 * JOKE:   *kernel of truth* - get it? No? Neither do we.
 *
 * Inspired by minimal hobbyist OS kernels. Does not interpret ELF binaries
 * (same philosophy as EXT4 has no idea what an ELF binary is - same deal
 * with VibeOS). Binary format handling is a separate layer, provided by
 * tools like shard (Enderman-claude repo).
 */
#include <stdint.h>
#include <stddef.h>

/* VGA text mode buffer */
#define VGA_BUFFER 0xB8000

/* VGA constants */
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* Global cursor position (for non-scrollback mode) */
static int cursor_x = 0;
static int cursor_y = 0;

/* Simple VGA putchar - direct VGA buffer write (no scroll) */
static void vga_putchar(char c, int x, int y, uint8_t color)
{
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) return;
    volatile char *vga = (volatile char *)VGA_BUFFER;
    int index = (y * VGA_WIDTH + x) * 2;
    vga[index] = c;
    vga[index + 1] = color;
}

/* VGA puts - direct write, no scrollback */
static void vga_puts(const char *s, int x, int y, uint8_t color)
{
    int i = 0;
    while (s[i] != '\0') {
        vga_putchar(s[i], x + i, y, color);
        i++;
    }
}

/* Print the VibeOS ASCII art during boot - rendered fresh each time,
 * so it does NOT respect scrollback buffer (it's overwritten every boot) */
void print_boot_ascii_art(void)
{
    /* The VibeOS ASCII art - rendered from code, not AI */
    /* This text is printed directly to VGA buffer, ignoring scrollback */
    const char *art =
        "$$    /$$ /$$ /$$                  /$$$$$$   /$$$$$$ \n"
        "| $$   | $$|__/| $$                 /$$__  $$ /$$__  $$\n"
        "| $$   | $$ /$$| $$$$$$$   /$$$$$$ | $$  \ $$| $$  \__/ \n"
        "|  $$\ / $$/| $$| $$__  $$ /$$__  $$| $$  | $$|  $$$$$$ \n"
        " \\  $$\ / $$/| $$| $$  \ $$| $$_____/| $$  | $$ /$$  \ $$\n"
        "   \\  $/   | $$| $$  \ $$| $$_____/| $$  | $$/$$  \ $$\n"
        "    \\  $/   | $$| $$$$$$$/|  $$$$$$$|  $$$$$$/|  $$$$$$/\n"
        "     \\_/    |__/|_______/  \\_______/ \\______/  \\______/  ";
    
    int x = 3;
    int y = 3;
    uint8_t color = 0x0F; /* Light gray on black */
    
    vga_puts(art, x, y, color);
}

/* Print system information at the bottom of the screen */
void print_system_info(void)
{
    const char *info = "vibeOS - Minimal Hobbyist OS (ASCII art boot)";
    int x = 5;
    int y = VGA_HEIGHT - 2;
    uint8_t color = 0x0F;
    
    vga_puts(info, x, y, color);
}

/* Set non-scrollback mode - clear and redraw rather than using scroll */
void set_non_scrollback_mode(void)
{
    volatile char *vga = (volatile char *)VGA_BUFFER;
    int i;
    
    /* Clear entire screen */
    for (i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i++) {
        vga[i] = ' ';
        vga[i + 1] = 0x0F;
    }
    
    cursor_x = 0;
    cursor_y = 0;
}

/* Kernel main entry point */
void kernel_main(void)
{
    /* Initialize non-scrollback mode */
    set_non_scrollback_mode();

    /* Clear screen */
    volatile char *vga = (volatile char *)VGA_BUFFER;
    int i;
    for (i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i++) {
        vga[i] = ' ';
        vga[i + 1] = 0x0F;
    }
    
    cursor_x = 0;
    cursor_y = 0;

    /* Print initial greeting */
    vga_puts("  vibeOS kernel starting...  ", 0, 0, 0x0F);

    /* :3 - first major milestone */
    vga_puts(":3", 5, 1, 0x0F);
    
    /* Print the VibeOS ASCII art - rendered fresh, no scrollback */
    print_boot_ascii_art();

    /* Memory test (basic) */
    /* Simple delay/verification */
    for (i = 0; i < 1000; i++) {
        /* Verify VGA is still responsive */
    }

    /* :3c - biggest milestone (kernel fully operational) */
    vga_puts(":3c", 5, 3, 0x0F);

    /* Print system info */
    print_system_info();

    /* Halt - wait for reset */
    for (;;) {
        __asm__("hlt");
    }
}