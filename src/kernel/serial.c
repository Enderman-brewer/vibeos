/* serial.c - Serial port driver for COM1
 * =================================
 * PURPOSE: Provides polled output to the serial port (COM1) for headless debugging.
 *          Allows developers to see kernel output without a VGA monitor.
 * NOTES:  I/O ports: COM1 data = 0x3F8, COM1 command = 0x3F8.
 *         Used when no monitor is attached or for kernel diagnostics.
 * JOKE:   *serial killer* - because it kills time... on a serial port.
 *       (Please don't actually kill anyone, we need you for the OS.)
 *
 * Provides: serial_init(), serial_putchar(), serial_puts(),
 *           serial_available(), serial_getchar().
 * Philosophy: Same as the OS-wide principle - "excluding the bin".
 *           Serial output is separate from filesystem (vibefs 1) and
 *           binary format handling (shard/ELF). It's just output.
 */
#include <stdint.h>

/* COM1 port addresses */
#define COM1_DATA   0x3F8
#define COM1_CMD    0x3F8

/* Serial port control registers */
#define COM_REG_DATA    0   /* Data register */
#define COM_REG_INTEN   1 /* Interrupt enable register */
#define COM_REG_ENABLE  1 /* Enable registers */
#define COM_REG_LINECT  3 /* Line control register */
#define COM_REG_MODE    4 /* Mode register */
#define COM_REG_FIFO    5 /* FIFO control register */

/* Line control register bits */
#define LCR_DLAB        0x80   /* Divisor latch access bit */
#define LCR_WLEN8       0x03   /* Word length 8 bits */
#define LCR_STOP        0x04   /* One stop bit */
#define LCR_PEN         0x08   /* Parity enable */
#define LCR_EPS         0x10   /* Even parity select */
#define LCR_SBRK        0x20   /* Set break */

/* Mode register bits */
#define MR_DLAB         0x80   /* Divisor latch access bit */
#define MR_PARITY_DIS   0x00   /* Parity disabled */
#define MR_1_STOP       0x00   /* One stop bit */
#define MR_8_DATA       0x03   /* 8 data bits */
#define MR_SET_BAUD     0x00   /* Set baud rate */

/* Baud rates for 115200 at 1.8432MHz */
#define BAUD_115200 18

/* Initialize serial port */
void serial_init(void)
{
    /* Set divisor latch for baud rate selection */
    outb(COM1_DATA, LCR_DLAB);
    outb(COM1_CMD, BAUD_115200 & 0xFF);
    outb(COM1_CMD + 1, (BAUD_115200 >> 8) & 0xFF);

    /* Set line control: 8 data bits, 1 stop bit, no parity */
    outb(COM1_DATA, LCR_WLEN8);

    /* Enable FIFO and clear them */
    outb(COM1_CMD + 2, 0xC7); /* Enable FIFO, clear rx/tx, 14-byte threshold */

    /* Set FIFO timeout to maximum */
    outb(COM1_CMD + 3, 0x00);
}

/* Put a character to serial port */
void serial_putchar(char c)
{
    /* Wait for transmitter to be ready */
    while (inb(COM1_DATA + 5) & 0x20) {
        /* Transmit buffer full - wait */
    }
    outb(COM1_DATA, c);
}

/* Put a string to serial port */
void serial_puts(const char *s)
{
    while (*s) {
        serial_putchar(*s);
        s++;
    }
}

/* Check if character available from serial */
int serial_available(void)
{
    return (inb(COM1_DATA + 5) & 0x01);
}

/* Get character from serial */
char serial_getchar(void)
{
    while (!(inb(COM1_DATA + 5) & 0x01)) {
        /* Wait for data */
    }
    return inb(COM1_DATA);
}