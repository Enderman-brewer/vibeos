/* dm.h - Display Manager header */
#ifndef DM_H
#define DM_H

#include <stdint.h>

/* User structure */
typedef struct {
    char username[32];
    int auto_login;
    int logged_in;
} User;

/* Function prototypes */
void dm_init(void);
int dm_add_user(const char *username, int auto_login);
void dm_remove_user(int idx);
int dm_get_user_index(const char *username);
void dm_set_current_user(int idx);
int dm_get_current_user(void);
int dm_is_logged_in(void);
void dm_enable_auto_login(const char *username, int timeout);
void dm_disable_auto_login(void);
int dm_handle_login(const char *username);
int dm_get_users(User *output, int max_count);
void dm_draw_login_screen(void);

#endif /* DM_H */