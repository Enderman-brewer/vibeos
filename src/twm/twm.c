/* twm.c - Tab Window Manager (minimal)
 * =================================
 * PURPOSE: Minimal tiling window manager for vibeOS.
 *          Supports window creation, resizing, moving, and focus management.
 * NOTES:  Tiles windows vertically on the screen.
 *         Maximum 32 windows supported.
 * JOKE:   *tab* - because we're managing tabs, not actually taking
 *       a tab from a bag. (Okay that joke is weak, but we're tiling!)
 *
 * Functions: twm_init(), twm_create_window(), twm_remove_window(),
 *            twm_focus_window(), twm_resize_window(), twm_move_window(),
 *            twm_draw_window(), twm_draw_all(), twm_layout().
 * Philosophy: Same as the OS-wide principle - "very basic" without
 *           over-engineering. No drag-and-drop, no workspaces, no
 *           animations. Just pure, simple tiling.
 *           Same as vibefs 1's "very basic data correction" philosophy.
 */
#include <stdint.h>
#include "graphics.h"

/* Window structure */
typedef struct {
    int x, y;        /* Position */
    int w, h;        /* Dimensions */
    int border;      /* Border width */
    uint8_t color;   /* Border color */
    int visible;     /* Is window visible? */
    char title[64];  /* Window title */
} Window;

/* Global window state */
#define MAX_WINDOWS 32
static Window windows[MAX_WINDOWS];
static int num_windows = 0;
static int focused_window = -1;

/* Initialize the window manager */
void twm_init(void)
{
    /* Clear all windows */
    for (int i = 0; i < MAX_WINDOWS; i++) {
        windows[i].visible = 0;
        windows[i].border = 2;
    }
    num_windows = 0;
    focused_window = -1;
    
    /* Create default system windows here */
    /* For now, just initialize empty state */
}

/* Create a new window */
int twm_create_window(int x, int y, int w, int h, const char *title)
{
    if (num_windows >= MAX_WINDOWS) return -1;
    
    Window *win = &windows[num_windows];
    win->x = x;
    win->y = y;
    win->w = w;
    win->h = h;
    win->border = 2;
    win->visible = 1;
    
    /* Truncate title if too long */
    int i;
    for (i = 0; title[i] && i < 63; i++) {
        win->title[i] = title[i];
    }
    win->title[i] = '\0';
    
    num_windows++;
    return num_windows - 1;
}

/* Remove a window */
void twm_remove_window(int idx)
{
    if (idx < 0 || idx >= num_windows) return;
    
    /* Shift remaining windows down */
    for (int i = idx; i < num_windows - 1; i++) {
        windows[i] = windows[i + 1];
    }
    num_windows--;
}

/* Focus a window */
void twm_focus_window(int idx)
{
    if (idx < 0 || idx >= num_windows) return;
    
    focused_window = idx;
    
    /* Redraw all windows with new focus */
    for (int i = 0; i < num_windows; i++) {
        twm_draw_window_border(i);
    }
}

/* Get focused window index */
int twm_get_focused(void)
{
    return focused_window;
}

/* Resize window */
void twm_resize_window(int idx, int w, int h)
{
    if (idx < 0 || idx >= num_windows) return;
    
    windows[idx].w = w;
    windows[idx].h = h;
    
    /* Redraw */
    twm_draw_window(idx);
}

/* Move window */
void twm_move_window(int idx, int x, int y)
{
    if (idx < 0 || idx >= num_windows) return;
    
    windows[idx].x = x;
    windows[idx].y = y;
    
    /* Redraw */
    twm_draw_window(idx);
}

/* Draw window border */
static void twm_draw_window_border(int idx)
{
    if (idx < 0 || idx >= num_windows) return;
    
    Window *win = &windows[idx];
    if (!win->visible) return;
    
    uint16_t color = win == &windows[focused_window] ? 0x0F : 0x07; /* Focused: light gray, Unfocused: gray */
    
    /* Draw top border */
    for (int x = win->x - 1; x < win->x + win->w + 1; x++) {
        graphics_putchar(0xDB, x, win->y - 1, color); /* Top horizontal */
    }
    
    /* Draw bottom border */
    for (int x = win->x - 1; x < win->x + win->w + 1; x++) {
        graphics_putchar(0xDB, x, win->y + win->h + 1, color);
    }
    
    /* Draw left border */
    for (int y = win->y; y < win->y + win->h; y++) {
        graphics_putchar(0xDB, win->x - 1, y, color);
    }
    
    /* Draw right border */
    for (int y = win->y; y < win->y + win->h; y++) {
        graphics_putchar(0xDB, win->x + win->w + 1, y, color);
    }
    
    /* Draw title bar */
    for (int x = win->x; x < win->x + win->w; x++) {
        graphics_putchar(win->title[x - win->x], x, win->y, color);
    }
}

/* Draw window content area */
static void twm_draw_window_content(int idx)
{
    if (idx < 0 || idx >= num_windows) return;
    
    Window *win = &windows[idx];
    if (!win->visible) return;
    
    uint8_t bg_color = win == &windows[focused_window] ? 0x0F : 0x00;
    
    /* Fill interior */
    for (int y = win->y + 1; y < win->y + win->h; y++) {
        for (int x = win->x + 1; x < win->x + win->w; x++) {
            graphics_putchar(' ', x, y, bg_color);
        }
    }
}

/* Draw a specific window */
void twm_draw_window(int idx)
{
    if (idx < 0 || idx >= num_windows) return;
    twm_draw_window_border(idx);
    twm_draw_window_content(idx);
}

/* Draw all windows */
void twm_draw_all(void)
{
    for (int i = 0; i < num_windows; i++) {
        twm_draw_window(i);
    }
}

/* Handle input - simple version */
void twm_handle_input(int scancode, char ascii)
{
    /* Very basic input handling - just for demo */
    /* In a real OS, this would handle keyboard/mouse input */
    (void)scancode;
    (void)ascii;
}

/* Default window layout - tile windows */
void twm_layout(void)
{
    if (num_windows == 0) return;
    
    /* Simple tiling: split screen vertically */
    int screen_w = 80;
    int screen_h = 25;
    int window_w = screen_w / num_windows;
    int window_h = screen_h - 2;
    
    for (int i = 0; i < num_windows; i++) {
        twm_remove_window(i); /* Remove to re-layout */
        twm_create_window(i * window_w, 1, window_w, window_h, 
                          windows[i].title);
    }
    
    twm_draw_all();
}