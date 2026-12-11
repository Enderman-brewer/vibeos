# vibeOS Mistakes and Issues Summary
*===============================*

This file compiles all the mistakes, errors, and inaccuracies found across the
project's markdown documentation and the actual codebase. Each entry references
the documenting md file, the issue description, and the actual code location.

---

## 1. display_engine.c:99 - `fb_visible` vs `visible` typo/bug
-------------------------------------------------------------

**Documented in**: `issues.md` item 8, `optimise.md` (implicitly)

**Issue**: In `display_engine_init()` at `display_engine.c:99`, the code writes:
```c
fb_visible = 1;
```
But the `DisplayEngine` struct defined at `display_engine.h:73` has the field:
```c
int visible;
```
The variable `fb_visible` is **not declared anywhere** - this is a bug where the
wrong variable name is used. It should be `visible = 1`.

**Impact**: The `visible` field will remain uninitialized (default zero/garbage),
potentially causing incorrect behavior when code checks whether the display engine
is visible. No getter/setter functions exist for this field either, as noted in
`issues.md` item 8.

**Code reference**:
- `display_engine.c:99` - `fb_visible = 1;` (bug: should be `visible = 1;`)
- `display_engine.h:73` - `int visible;` (struct field)
- `issues.md:48-50` - Documents the lack of getter/setter

**Fix**: Change `fb_visible = 1;` to `visible = 1;` in `display_engine_init()`.

---

## 2. Missing `graphics.h` header
---------------------------------

**Documented in**: `optimise.md` item 12, `issues.md` item 6, `wtf.md` item 9

**Issue**: Both `twm.c` (`twm.c:19`) and `display_engine.c` (`display_engine.c:33`)
include `"graphics.h"` via `#include "graphics.h"`, but **the file does not
exist** as a physical file in the repository. The `graphics.c` file exists at
`src/graphics/graphics.c` but provides its own internal definitions (color enums,
inline functions, function implementations) without a corresponding header.

**Impact**: 
- Builds may fail with strict compilers that reject implicit function
  declarations
- `twm.c` and `display_engine.c` depend on declarations that aren't formally
  provided
- The situation is noted as "may rely on implicit function declarations" in
  `optimise.md` item 12

**Code reference**:
- `twm.c:19` - `#include "graphics.h"`
- `display_engine.c:33` - `#include "graphics.h"`
- `src/graphics/graphics.c` - exists but has no `.h` file
- No `graphics.h` found in `src/graphics/` or anywhere in the repo

**Fix**: Create `src/graphics/graphics.h` with the VGA color/entry point
definitions that `graphics.c` uses, including:
- `VGA_WIDTH`, `VGA_HEIGHT` defines
- `vga_color()` inline function
- `vga_entry()` inline function
- Function prototypes for `graphics_init()`, `graphics_putchar()`, `graphics_puts()`, `graphics_print()`

---

## 3. Custom `strcmp` reimplementation in `dm.c`
---------------------------------------------------

**Documented in**: `optimise.md` item 2, `issues.md` item 6

**Issue**: `dm.c:233-238` implements a custom `strcmp` function instead of using
the standard library function from `<string.h>`:

```c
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
- As noted in `optimise.md` item 2, this "conflicts with standard library name
  if `<string.h>` is included"

**Code reference**:
- `dm.c:233-238` - custom `strcmp` implementation
- `issues.md:36-38` - flags this for fix

**Fix**: Include `<string.h>` and use the standard `strcmp`, or if keeping the
custom implementation, add NULL pointer checks and rename to avoid conflict
(e.g., `dm_strcmp`).

---

## 4. Summary of verification
-----------------------------

**md file accuracy check**: All three markdown files (`optimise.md`, `issues.md`,
`wtf.md`) are **accurate** in their descriptions of the codebase. Every location
they reference exists in the actual source code, and the described issues match
the code behavior:

- `optimise.md` correctly identifies all 5 duplicate screen clearing locations,
  the custom `strcmp` in `dm.c`, the busy-wait loop in `kernel.c`, the set_mode
  loop bounds issue, the render_window border clipping, the put_char placeholder
  rendering, the fill_rect clamping logic, the TWM layout inefficiency, the
  graphics.c vs kernel.c overlap, the boot sector redundancy, and the TWM
  handle_input no-op.

- `issues.md` correctly lists all 8 code bugs plus 40+ unimplemented features
  from the roadmap, with accurate line references.

- `wtf.md` correctly documents comment densities, hard-to-understand sections,
  and provides accurate code snippets with line counts.

**Actual code bugs found during verification**:
1. `display_engine.c:99` - `fb_visible = 1;` should be `visible = 1;` (wrong
   variable name, the struct field is `visible`)
2. Missing `graphics.h` header - `twm.c` and `display_engine.c` include a
   non-existent header file

These are the only actual code errors/mistakes discovered; the md files
themselves are accurate descriptions of the codebase state.