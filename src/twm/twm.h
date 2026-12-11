/* twm.h - Tab Window Manager header */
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