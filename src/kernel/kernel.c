/* kernel.c - Minimal kernel entry point */
void kernel_main(void)
{
    /* VGA text mode buffer at 0xB8000 */
    volatile char *vga = (volatile char *)0xB8000;

    /* Clear screen - write spaces */
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        vga[i] = ' ';
        vga[i + 1] = 0x0F; /* Light gray on black */
    }

    /* Print "kernel running" at position 0,0 */
    vga[0] = 'k';
    vga[1] = 0x0F;
    vga[2] = 'e';
    vga[3] = 0x0F;
    vga[4] = 'r';
    vga[5] = 0x0F;
    vga[6] = 'n';
    vga[7] = 0x0F;
    vga[8] = 'e';
    vga[9] = 0x0F;
    vga[10] = 'l';
    vga[11] = 0x0F;
    vga[12] = 'i';
    vga[13] = 0x0F;
    vga[14] = 'n';
    vga[15] = 0x0F;
    vga[16] = 'g';
    vga[17] = 0x0F;
    vga[18] = ' ';
    vga[19] = 0x0F;
    vga[20] = 'r';
    vga[21] = 0x0F;
    vga[22] = 'u';
    vga[23] = 0x0F;
    vga[24] = 'n';
    vga[25] = 0x0F;
    vga[26] = 'n';
    vga[27] = 0x0F;
    vga[28] = 'i';
    vga[29] = 0x0F;
    vga[30] = 'n';
    vga[31] = 0x0F;

    /* Halt - wait for reset */
    for (;;) {
        __asm__("hlt");
    }
}