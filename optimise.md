# vibeOS Code Optimisation Notes
*===============================*

Scanned codebase for duplicate, unoptimized, and redundant code. This document
covers all identified issues, their locations, and suggested optimisations.

## 1. Duplicate Screen Clearing Loops
-------------------------------------

The VGA screen clearing loop (clear 80x25 buffer at 0xB8000) appears in **5
different locations** with identical logic:

| Location | File:Line | Function |
|---|---|---|
| `kernel.c:88-91` | `set_non_scrollback_mode()` | Clears screen before kernel main |
| `kernel.c:104-109` | `kernel_main()` | Clears screen at kernel start |
| `graphics.c:59-64` | `graphics_init()` | Initializes VGA, clears screen |
| `display_engine.c:86-91` | `display_engine_init()` | Initializes display engine, clears screen |
| `display_engine.c:152-159` | `display_engine_clear()` | Clears display engine screen |

**Impact**: Code duplication increases maintenance burden and risk of
inconsistent behavior. If the clearing logic needs changing, all 5 sites must
be updated.

**Suggestion**: Create a single `vga_clear_screen()` helper function (or macro)
in a common header, and replace all 5 occurrences with calls to it.

---

## 2. Custom `strcmp` Reimplementation in dm.c
---------------------------------------------

`dm.c:233-238` implements a custom `strcmp` function instead of using the
standard library function from `<string.h>`.

```c
/* Simple string comparison */
int strcmp(const char *s1, const char *s2)
{
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i]) i++;
    return (s1[i] - s2[i]);
}
```

**Impact**: 
- Redundant code (standard `strcmp` already exists in `<string.h>`)
- Custom implementation may miss edge cases (NULL pointers, etc.)
- Conflicts with standard library name if `<string.h>` is included

**Suggestion**: 
- Include `<string.h>` and use the standard `strcmp`
- If keeping custom implementation, add NULL pointer checks and rename to
  avoid conflict (e.g., `dm_strcmp`)

**Reference**: issues.md item 6 flags this for fix.

---

## 3. Memory Test Busy-Wait May Be Optimized Away
-------------------------------------------------

`kernel.c:125-127`:
```c
/* Memory test (basic) */
/* Simple delay/verification */
for (i = 0; i < 1000; i++) {
    /* Verify VGA is still responsive */
}
```

**Impact**: The loop has no volatile memory access, so the compiler may
optimize it away entirely. The intended purpose (verifying VGA responsiveness
or introducing a delay) may not be achieved.

**Suggestion**: 
- Add a volatile access inside the loop, or
- Use `ud2` instruction, or
- Remove if the delay/verification is not needed

**Reference**: issues.md item 7 flags this for fix.

---

## 4. Display Engine `set_mode` Loop Bounds Issue
-------------------------------------------------

`display_engine.c:114-119`:
```c
for (int y = 0; y < fb_height && y < DEFAULT_HEIGHT; y++) {
    for (int x = 0; x < fb_width && x < DEFAULT_WIDTH; x++) {
```

**Impact**: If `fb_height > DEFAULT_HEIGHT`, the screen won't be fully cleared
on mode change. Same issue horizontally. The conditions `&& y < DEFAULT_HEIGHT`
and `&& x < DEFAULT_WIDTH` are incorrect when the framebuffer is larger than
the default 80x25.

**Suggestion**: Remove the `&& y < DEFAULT_HEIGHT` / `&& x < DEFAULT_WIDTH`
conditions and use just `y < fb_height` / `x < fb_width`.

**Reference**: issues.md item 1 flags this for fix.

---

## 5. Display Engine `render_window` Negative Border Clipping
--------------------------------------------------------------

`display_engine.c:250-263`:
```c
void display_engine_render_window(int x, int y, int w, int h, uint32_t border_color, uint32_t bg_color)
{
    /* Draw border */
    display_engine_fill_rect(x - 2, y - 2, w + 4, 2, border_color);      /* Top */
    display_engine_fill_rect(x - 2, y + h, w + 4, 2, border_color);        /* Bottom */
    display_engine_fill_rect(x - 2, y, 2, h, border_color);                /* Left */
    display_engine_fill_rect(x + w, y, 2, h, border_color);                /* Right */
```

**Impact**: Borders are drawn at `x - 2, y - 2` which can go negative and
cause out-of-bounds VGA buffer access (though `display_engine_put_pixel`
does check bounds, the rect dimensions may be wrong).

**Suggestion**: Add clipping or ensure border drawing handles negative
coordinates properly.

**Reference**: issues.md item 2 flags this for fix.

---

## 6. Display Engine `put_char` Placeholder Rendering
-------------------------------------------------------

`display_engine.c:194-211`:
```c
void display_engine_put_char(char c, int x, int y, uint32_t fg_color, uint32_t bg_color)
{
    /* Simple 8x8 font rendering */
    uint8_t font_data[8] = {0};

    /* Simple ASCII font - hardcoded for basic chars */
    /* In a real implementation, this would use a font file */

    /* For now, just draw a placeholder */
    int index = y * fb_width + x;
    if (c >= 32 && c <= 126) {
        /* Draw block character as placeholder */
        framebuffer[index] = (fg_color & 0xFF) | ((bg_color & 0xFF) << 8);
    }
}
```

**Impact**: 
- Doesn't actually render 8x8 font data - just draws a single-pixel placeholder
  at the character grid position
- Color handling is simplistic and doesn't properly combine foreground and
  background for VGA 16-color mode

**Suggestion**: Implement proper 8x8 font rendering or at least correct color
attribute computation. Consider using a font data table or delegating to the
graphics driver.

**Reference**: issues.md item 3 flags this for fix.

---

## 7. Display Engine `fill_rect` Clamping Logic
------------------------------------------------

`display_engine.c:162-175`:
```c
void display_engine_fill_rect(int x, int y, int w, int h, uint32_t color)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x >= fb_width || y >= fb_height) return;
    if (x + w > fb_width) w = fb_width - x;
    if (y + h > fb_height) h = fb_height - y;
    
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            display_engine_put_pixel(xx, yy, color);
        }
    }
}
```

**Impact**: After clamping `if (x < 0) { w += x; x = 0; }`, the width `w`
may become negative if the original rect was entirely off-screen, leading to
zero-iteration loops that are correct but confusing.

**Suggestion**: Add a check `if (w <= 0 || h <= 0) return;` after clamping.

**Reference**: issues.md item 4 flags this for fix.

---

## 8. TWM `layout` Inefficiency - Remove and Recreate All Windows
------------------------------------------------------------------

`twm.c:211-228`:
```c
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
```

**Impact**: The layout function removes all windows and recreates them from
scratch every time layout is called. This is O(n) removals + O(n) creations,
when a simple repositioning would be O(n). Also, window IDs shift after
removal, requiring title preservation.

**Suggestion**: Instead of remove+create, simply reposition each window in
place without removing/recreating. Or at minimum, save and restore window
titles/properties.

---

## 9. Overlapping VGA Text Mode Functionality: `graphics.c` vs `kernel.c`
-----------------------------------------------------------------------------

Both `graphics.c` and `kernel.c` provide VGA text mode output functions with
similar capabilities:

| Function | `kernel.c` | `graphics.c` |
|---|---|---|
| `vga_putchar` / `graphics_putchar` | ✓ | ✓ |
| `vga_puts` / `graphics_puts` | ✓ | ✓ |
| VGA buffer at 0xB8000 | ✓ (static volatile char*) | ✓ (static volatile uint16_t*) |
| Color support | ✓ (uint8_t color) | ✓ (enum vga_color + color()) |

**Impact**: Duplicate functionality across the codebase. The kernel has its
own `vga_putchar`/`vga_puts` static functions, while `graphics.c` provides
identical functions with a different internal representation (uint16_t vs char*).

**Suggestion**: 
- Consolidate: Either use `graphics.c` functions from the kernel, or
  extract a common header with shared VGA utility functions.
- The display_engine.c already includes `graphics.h` (which seems to be
  included via twm.c's `#include "graphics.h"`), suggesting graphics.c is
  intended as the primary VGA driver.

**Note**: `graphics.h` was not found as a physical file in the codebase, but
both `twm.c` and `display_engine.c` include it. This may be a missing header
or an implicit inclusion.

---

## 10. Boot Sector Message Redundancy: `boot.asm` vs `VibeBoot.asm`
-----------------------------------------------------------------------

| File | Messages | Lines |
|---|---|---|
| `boot.asm` | `hello_msg: "Hello, vibeOS!"` | 26-27 |
| `VibeBoot.asm` | `VibeBoot_msg: "VibeBoot v0.1 starting..."`<br>`version_msg: "vibeOS by Enderman-breaker"`<br>`loading_msg: "Loading kernel..."` | 49-51 |

**Impact**: Two boot sectors with similar structure but different messages.
`boot.asm` is the minimal "Hello, World!" boot sector (512 bytes with 0xAA55
magic). `VibeBoot.asm` is an enhanced version with version and loading messages.

**Suggestion**: 
- If `VibeBoot.asm` is the intended boot sector, replace `boot.asm` with it
  or merge the message strings.
- If both are needed, document the distinction and consider consolidating the
  build process to use one consistently.

---

## 11. TWM `handle_input` Does Nothing
----------------------------------------

`twm.c:202-208`:
```c
void twm_handle_input(int scancode, char ascii)
{
    /* Very basic input handling - just for demo */
    /* In a real OS, this would handle keyboard/mouse input */
    (void)scancode;
    (void)ascii;
}
```

**Impact**: Input handling is a no-op. The function merely casts parameters to
void, meaning no keyboard or mouse input is processed. This is flagged as a
known limitation in issues.md item 5, but worth noting in optimisation context.

**Suggestion**: Implement basic keyboard input handling or mark clearly as
placeholder for future development.

---

## 12. Missing `graphics.h` Header
-----------------------------------

Both `twm.c` (`#include "graphics.h"` at line 19) and `display_engine.c`
(`#include "graphics.h"` at line 33) include a `graphics.h` header that does
not exist as a physical file in the repository. The `graphics.c` file exists
but provides its own internal definitions without a corresponding header.

**Impact**: Build may fail or rely on implicit function declarations, which
are C89/C99 compatible but discouraged and may not work with strict compilers.

**Suggestion**: Create `graphics.h` with the VGA color/entry point definitions
that `graphics.c` uses, or ensure the functions are declared in a way that
works without a separate header.

**Contents needed for `graphics.h`** (based on `graphics.c`):
- `VGA_WIDTH`, `VGA_HEIGHT` defines
- `vga_color()` inline function
- `vga_entry()` inline function
- Function prototypes for `graphics_init()`, `graphics_putchar()`, `graphics_puts()`, `graphics_print()`

---

## 13. Serial and Kernel I/O Port Patterns
-------------------------------------------

Both `kernel.c` and `serial.c` use direct x86 I/O port instructions (`outb`,
`inb`) for hardware communication, but with different patterns:

- `kernel.c`: Uses VGA buffer at fixed address 0xB8000 (memory-mapped I/O)
- `serial.c`: Uses COM1 data/command ports at 0x3F8 (port I/O)

**Impact**: No direct redundancy, but both demonstrate the "excluding the bin"
philosophy - output is output whether to VGA or serial. The code is consistent
in this design philosophy but could benefit from a common I/O abstraction layer
if more devices are added.

**Suggestion**: No immediate fix needed, but consider a common I/O wrapper if
additional hardware drivers are added.

---

## 14. Summary of Optimisation Opportunities
--------------------------------------------

| Priority | Issue | Location | Effort |
|---|---|---|---|
| High | Duplicate screen clearing (5 sites) | kernel.c, graphics.c, display_engine.c | Create `vga_clear_screen()` helper |
| High | Custom `strcmp` in dm.c | dm.c:233-238 | Replace with `<string.h>` `strcmp` |
| Medium | Busy-wait optimization in kernel.c | kernel.c:125-127 | Add volatile or remove |
| Medium | Display engine set_mode loop bounds | display_engine.c:114-119 | Remove DEFAULT_HEIGHT/Width conditions |
| Medium | Display engine put_char placeholder | display_engine.c:194-211 | Implement proper font rendering |
| Medium | Display engine fill_rect clamping | display_engine.c:162-175 | Add w/h <= 0 check after clamping |
| Low | Render_window negative border clipping | display_engine.c:250-263 | Add clipping logic |
| Low | TWM layout inefficiency | twm.c:211-228 | Reposition instead of remove+create |
| Low | Missing graphics.h header | N/A | Create graphics.h from graphics.c definitions |
| Low | Boot sector redundancy | boot.asm, VibeBoot.asm | Consolidate to one boot sector |
| Low | TWM handle_input no-op | twm.c:202-208 | Implement basic input handling |

*End of optimise.md*