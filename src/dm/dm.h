/* dm.h - Display Manager header
 * =================================
 * PURPOSE: Header file for the Display Manager (DM) module.
 *          Defines the User structure and function prototypes.
 * NOTES:  User structure contains username, auto_login flag, and logged_in status.
 * JOKE:   *dm* - not a hard drive part, but a login manager.
 *       (We kept looking for a *disk* joke but remembered:
 *        vibefs 1 has the recycle bin. This is just a login.)
 *
 * Structure: User { username[32], auto_login, logged_in }.
 * Functions: dm_init, dm_add_user, dm_remove_user, dm_get_user_index,
 *            dm_set_current_user, dm_get_current_user, dm_is_logged_in,
 *            dm_enable_auto_login, dm_disable_auto_login,
 *            dm_handle_login, dm_get_users, dm_draw_login_screen.
 *
 * Philosophy: "Very basic" - same principle as vibefs 1's "very basic
 *             data correction", TWM's "very basic" window management,
 *             Display Engine's "very basic" graphics, and the OS-wide
 *             "excluding the bin" design.
 *           - DM handles user authentication.
 *           - Does NOT manage ELF binaries (shard's job).
 *           - Does NOT manage block allocation (vibefs 1's job).
 *           - Does NOT manage network packets (network stack's job).
 *           - Does NOT manage display output (Display Engine's job).
 *           Separation of concerns! Each layer does one thing.
 *
 *           Same as "EXT4 has no idea what an ELF binary is, same deal
 *           with VibeOS" - DM just handles login, nothing else!
 *
 *           (Yes, we're beating that analogy to death. Deal with it.)
 */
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