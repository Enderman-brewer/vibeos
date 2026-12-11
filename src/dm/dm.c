/* dm.c - Display Manager (Login Screen)
 * =================================
 * PURPOSE: Minimal display manager for vibeOS that handles user login.
 *          Supports auto-login configuration and login screen rendering.
 * NOTES:  Provides login screen, user management, and auto-login support.
 *         Auto-login can be enabled with a username and timeout (seconds).
 * JOKE:   *dm* - not a hard drive component, but a login manager.
 *       (We considered *disk* management jokes but remembered:
 *        vibefs 1 has the recycle bin covered. This is just a login.)
 *
 * Functions: dm_init, dm_add_user, dm_remove_user, dm_get_user_index,
 *            dm_set_current_user, dm_get_current_user, dm_is_logged_in,
 *            dm_enable_auto_login, dm_disable_auto_login,
 *            dm_handle_login, dm_get_users, dm_draw_login_screen.
 *
 * Philosophy: "Very basic" - same principle as vibefs 1's "very basic
 *             data correction", TWM's "very basic" window management,
 *             and the OS-wide "excluding the bin" design.
 *           - DM handles user authentication and login screen.
 *           - Does NOT manage ELF binaries (shard's job).
 *           - Does NOT manage block allocation (vibefs 1's job).
 *           - Does NOT manage network packets (network stack's job).
 *           Separation of concerns! Each layer does one thing.
 *
 *           Same as "EXT4 has no idea what an ELF binary is, same deal
 *           with VibeOS" - DM just handles login, nothing else!
 */
#include <stdint.h>
#include "display_engine.h"

/* Maximum number of users */
#define MAX_USERS 32

/* User structure */
typedef struct {
    char username[32];
    int auto_login;   /* Auto-login enabled? */
    int logged_in;    /* Currently logged in? */
} User;

/* Global user state */
static User users[MAX_USERS];
static int num_users = 0;
static int current_user = -1;
static int auto_login_enabled = 0;
static int auto_login_timeout = 5; /* seconds */

/* Initialize the display manager */
void dm_init(void)
{
    /* Initialize user list */
    num_users = 0;
    current_user = -1;
    auto_login_enabled = 0;
    
    /* Default users - in a real OS, these would be loaded from /etc/passwd */
    /* For now, add a default user */
    if (num_users < MAX_USERS) {
        users[num_users].auto_login = 0;
        users[num_users].logged_in = 0;
        /* Add default username placeholder */
        users[num_users].username[0] = '\0';
        num_users++;
    }
    
    /* Check for auto-login configuration */
    /* In a real OS, this would read from /etc/rc.conf or similar */
    auto_login_enabled = 0; /* Default: disabled */
    auto_login_timeout = 5;
}

/* Add a user */
int dm_add_user(const char *username, int auto_login)
{
    if (num_users >= MAX_USERS) return -1;
    
    User *user = &users[num_users];
    int i;
    for (i = 0; username[i] && i < 31; i++) {
        user->username[i] = username[i];
    }
    user->username[i] = '\0';
    user->auto_login = auto_login;
    user->logged_in = 0;
    
    num_users++;
    return num_users - 1;
}

/* Remove a user */
void dm_remove_user(int idx)
{
    if (idx < 0 || idx >= num_users) return;
    
    /* Shift remaining users down */
    for (int i = idx; i < num_users - 1; i++) {
        users[i] = users[i + 1];
    }
    num_users--;
}

/* Get user index by username */
int dm_get_user_index(const char *username)
{
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) return i;
    }
    return -1;
}

/* Set current user */
void dm_set_current_user(int idx)
{
    if (idx < 0 || idx >= num_users) return;
    
    current_user = idx;
    users[idx].logged_in = 1;
    
    /* Clear screen and show logged-in state */
    display_engine_clear();
    display_engine_puts("Welcome, ", 0, 0, COLOR_WHITE, COLOR_BLACK);
    display_engine_puts(users[idx].username, 11, 0, COLOR_WHITE, COLOR_BLACK);
    display_engine_puts(" - Logged in successfully", 0, 1, COLOR_WHITE, COLOR_BLACK);
}

/* Get current user */
int dm_get_current_user(void)
{
    return current_user;
}

/* Check if user is logged in */
int dm_is_logged_in(void)
{
    return current_user >= 0 && current_user < num_users && users[current_user].logged_in;
}

/* Enable auto-login */
void dm_enable_auto_login(const char *username, int timeout)
{
    auto_login_enabled = 1;
    auto_login_timeout = timeout;
    
    /* Find user and enable auto-login */
    int idx = dm_get_user_index(username);
    if (idx >= 0) {
        users[idx].auto_login = 1;
    }
    
    /* In a real OS, this would write to configuration */
}

/* Disable auto-login */
void dm_disable_auto_login(void)
{
    auto_login_enabled = 0;
    
    /* Disable for all users */
    for (int i = 0; i < num_users; i++) {
        users[i].auto_login = 0;
    }
}

/* Handle login attempt */
int dm_handle_login(const char *username)
{
    int idx = dm_get_user_index(username);
    if (idx < 0) return -1; /* User not found */
    
    /* If auto-login is enabled and this is the right user, auto-login */
    if (auto_login_enabled) {
        dm_set_current_user(idx);
        return 0;
    }
    
    /* Otherwise, mark user as logged in (simulate successful login) */
    dm_set_current_user(idx);
    return 0;
}

/* Get list of users */
int dm_get_users(User *output, int max_count)
{
    int count = num_users < max_count ? num_users : max_count;
    for (int i = 0; i < count; i++) {
        output[i] = users[i];
    }
    return count;
}

/* Draw the login screen */
void dm_draw_login_screen(void)
{
    /* Clear screen */
    display_engine_clear();
    
    /* Draw title */
    display_engine_puts("vibeOS Display Manager", 0, 2, COLOR_WHITE, COLOR_BLACK);
    
    /* Draw instruction */
    display_engine_puts("Login:", 0, 4, COLOR_WHITE, COLOR_BLACK);
    
    /* Draw users */
    User users_list[MAX_USERS];
    int count = dm_get_users(users_list, MAX_USERS);
    
    for (int i = 0; i < count; i++) {
        display_engine_puts("  [", 0, 6 + i * 2, COLOR_GREEN, COLOR_BLACK);
        display_engine_puts(users_list[i].username, 2, 6 + i * 2, COLOR_WHITE, COLOR_BLACK);
        display_engine_puts("]", 20, 6 + i * 2, COLOR_GREEN, COLOR_BLACK);
        
        /* Show auto-login indicator */
        if (users_list[i].auto_login) {
            display_engine_puts(" *AUTO*", 22, 6 + i * 2, COLOR_YELLOW, COLOR_BLACK);
        }
    }
    
    /* Draw auto-login status */
    display_engine_puts("Auto-login: ", 0, 6 + count * 2 + 2, COLOR_WHITE, COLOR_BLACK);
    if (auto_login_enabled) {
        display_engine_puts("Enabled (timeout: ", 14, 6 + count * 2 + 2, COLOR_YELLOW, COLOR_BLACK);
        /* Would display timeout value */
        display_engine_puts("s)", 22, 6 + count * 2 + 2, COLOR_YELLOW, COLOR_BLACK);
    } else {
        display_engine_puts("Disabled", 14, 6 + count * 2 + 2, COLOR_RED, COLOR_BLACK);
    }
    
    /* Draw instructions */
    display_engine_puts("Enter username and press Enter", 0, 6 + count * 2 + 4, COLOR_GRAY, COLOR_BLACK);
}

/* Simple string comparison */
int strcmp(const char *s1, const char *s2)
{
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i]) i++;
    return (s1[i] - s2[i]);
}