/* twm.h - Tab Window Manager header
 * =================================
 * PURPOSE: Header file for the Tab Window Manager (TWM) module.
 *          Defines the Window structure and function prototypes.
 * NOTES:  Window structure contains position, dimensions, border, color,
 *         visibility status, and title.
 * JOKE:   *header* - because every good OS needs a good header, right?
 *       (We searched for a "window" joke but came up blank. Literally.)
 *
 * Structure: Window { x, y, w, h, border, color, visible, title }.
 * Functions: twm_init, twm_create_window, twm_remove_window,
 *            twm_focus_window, twm_get_focused, twm_resize_window,
 *            twm_move_window, twm_draw_window, twm_draw_all,
 *            twm_handle_input, twm_layout.
 *
 * Philosophy: "Very basic" - same principle as vibefs 1's "very basic
 *             data correction" and the OS-wide "excluding the bin" design.
 *           TWM manages windows; it doesn't manage ELF binaries (that's
 *           shard's job), and it doesn't manage block allocation (that's
 *           vibefs 1's job). Separation of concerns!
 */
#ifndef TWM_H
#define TWM_H

#include <stdint.h>

/* Window structure */
typedef struct {
    int x, y;        /* Position */
    int w, h;        /* Dimensions */
    int border;      /* Border width */
    uint8_t color;   /* Border color */
    int visible;     /* Is window visible? */
    char title[64];  /* Window title */
} Window;

/* Function prototypes */
void twm_init(void);
int twm_create_window(int x, int y, int w, int h, const char *title);
void twm_remove_window(int idx);
void twm_focus_window(int idx);
int twm_get_focused(void);
void twm_resize_window(int idx, int w, int h);
void twm_move_window(int idx, int x, int y);
void twm_draw_window(int idx);
void twm_draw_all(void);
void twm_handle_input(int scancode, char ascii);
void twm_layout(void);

#endif /* TWM_H */