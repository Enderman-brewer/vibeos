# vibeOS Issues and Fixes Checklist
* ==================================

## Code Bugs
* --

### display_engine.c

1. [ ] **display_engine_set_mode loop bounds** (display_engine.c:114-119)
   - The inner loop conditions use `y < fb_height && y < DEFAULT_HEIGHT` and `x < fb_width && x < DEFAULT_WIDTH`.
   - If fb_height > DEFAULT_HEIGHT, the screen won't be fully cleared on mode change.
   - If fb_width > DEFAULT_WIDTH, the same issue occurs horizontally.
   - Fix: Remove the `&& y < DEFAULT_HEIGHT` / `&& x < DEFAULT_WIDTH` conditions, use just `y < fb_height` / `x < fb_width`.

2. [ ] **display_engine_render_window negative border clipping** (display_engine.c:250-263)
   - Borders are drawn at `x - 2, y - 2` which can go negative and cause out-of-bounds VGA buffer access.
   - Fix: Add clipping or ensure the border drawing functions handle negative coordinates (they already check `x < 0` in put_pixel, but the rect dimensions may be wrong).

3. [ ] **display_engine_put_char placeholder rendering** (display_engine.c:194-211)
   - The function doesn't actually render 8x8 font data - it just draws a single-pixel placeholder at the character grid position.
   - The color handling is also simplistic: `framebuffer[index] = (fg_color & 0xFF) | ((bg_color & 0xFF) << 8);` doesn't properly combine foreground and background for VGA 16-color mode.
   - Fix: Implement proper 8x8 font rendering or at least correct color attribute computation.

4. [ ] **display_engine_fill_rect clamping logic** (display_engine.c:162-175)
   - After clamping `if (x < 0) { w += x; x = 0; }`, the width `w` may become negative if the original rect was entirely off-screen, leading to zero-iteration loops that are correct but confusing.
   - Fix: Add a check `if (w <= 0 || h <= 0) return;` after clamping.

### twm.c

5. [ ] **twm_handle_input does nothing** (twm.c:202-208)
   - The function merely casts scancode/ascii to void with no actual input handling.
   - Fix: Implement basic keyboard/mouse input handling or mark as placeholder for future development.

### dm.c

6. [ ] **Reimplemented strcmp in dm.c** (dm.c:233-238)
   - A custom `strcmp` is reimplemented instead of using the standard library function.
   - Fix: Include `<string.h>` and use `strcmp`, or keep the custom implementation but ensure it handles edge cases (NULL pointers).

### kernel.c

7. [ ] **Memory test busy-wait may be optimized away** (kernel.c:125-127)
   - The loop `for (i = 0; i < 1000; i++) { /* Verify VGA is still responsive */ }` has no volatile memory access, so the compiler may optimize it away entirely.
   - Fix: Add a volatile access or use `ud2` instruction, or remove if not needed.

### General

8. [ ] **display_engine.c: fb_visible field not declared as static/accessor** (display_engine.h:74)
   - The `visible` field in the DisplayEngine struct is set in `display_engine_init` but there's no getter/setter function to query or modify it externally.
   - Fix: Add `display_engine_get_visible()` and `display_engine_set_visible()` functions, or remove the field if not needed.

## Unimplemented Features (from Roadmap)
* --

### Phase 4: Tab Window Manager

9. [ ] **Expand TWM into proper implementation with virtual surfaces** (plans.md:83)
   - Currently TWM draws directly to VGA buffer without virtual surfaces or back buffering.
   - Fix: Integrate with display_engine for surface-based rendering.

10. [ ] **Add drag-and-drop support** (plans.md:84)
    - No drag-and-drop implementation exists in TWM.
    - Fix: Add mouse event handling and window dragging logic.

11. [ ] **Add workspace management** (plans.md:85)
    - TWM currently has a single workspace/tiling layout.
    - Fix: Add workspace switching and per-workspace window management.

12. [ ] **Add animation/transparency effects** (plans.md:86)
    - No effects implemented.
    - Fix: Add basic fade-in/out or transparency support.

### Phase 5: Display Engine

13. [ ] **Add virtual surface allocation (Wayland-style)** (plans.md:95)
    - Display engine manages physical framebuffer only, no virtual surfaces.
    - Fix: Implement virtual surface allocation and compositing.

14. [ ] **Add compositor for window composition** (plans.md:96)
    - No window composition beyond simple fill_rect operations.
    - Fix: Implement a compositor that combines multiple windows into the framebuffer.

15. [ ] **Add multi-monitor support** (plans.md:97)
    - Single framebuffer only, no multi-monitor detection or spanning.
    - Fix: Add multi-monitor configuration support.

16. [ ] **Add framebuffer object (FBO) support** (plans.md:98)
    - No FBO support for off-screen rendering.
    - Fix: Implement FBO-like off-screen buffer allocation.

### Phase 6: Display Manager

17. [ ] **Multi-user support with persistent accounts** (plans.md:105)
    - Users are initialized by default, no persistent storage.
    - Fix: Add user persistence via config files or simple storage.

18. [ ] **Password authentication (hashed)** (plans.md:106)
    - No password authentication; auto-login is the only mechanism.
    - Fix: Add password hashing and authentication flow.

19. [ ] **Graphical session selection** (plans.md:107)
    - No session selection after login.
    - Fix: Add session type selection (e.g., TWM, different window managers).

20. [ ] **Session recovery after crash** (plans.md:108)
    - No session persistence or recovery mechanism.
    - Fix: Add basic session save/restore functionality.

### Phase 7: Installation & Partitioner

21. [ ] **Text-based installer menu** (plans.md:111)
    - No installer exists; partitioning is not implemented.
    - Fix: Implement NCURSES-based or custom text installer.

22. [ ] **Disk partitioner (fdisk-like functionality)** (plans.md:112)
    - No partitioner implementation; partitioner directory is empty.
    - Fix: Implement basic partition table creation and manipulation.

23. [ ] **Filesystem creation (ext2/ext4 minimal support)** (plans.md:113)
    - No filesystem creation tools.
    - Fix: Minimal ext2/ext4 filesystem creation support.

24. [ ] **VibeFS 1 implementation** - padded allocation, recycle bin, URL-style paths (plans.md:114)
    - No filesystem implementation exists.
    - Fix: Implement VibeFS 1 with padded allocation, recycle bin, and URL-style paths (recbin://, root://).

25. [ ] **Bootloader installation (GRUB stage1/2 or custom)** (plans.md:115)
    - Only a minimal boot sector exists; no GRUB installation.
    - Fix: Add GRUB installation or custom bootloader setup.

26. [ ] **Partition table validation and formatting** (plans.md:116)
    - No partition table validation.
    - Fix: Add partition table reading, validation, and formatting.

27. [ ] **Post-install configuration wizard** (plans.md:117)
    - No post-install setup.
    - Fix: Add configuration wizard for post-install setup.

### Phase 8: Live Mode

28. [ ] **Build RAM disk / initramfs image** (plans.md:120)
    - No initramfs build support.
    - Fix: Add initramfs generation script.

29. [ ] **Live boot menu with boot options** (plans.md:121)
    - No boot menu during live mode.
    - Fix: Add boot menu with kernel selection options.

30. [ ] **Minimal userspace utilities (busybox-like)** (plans.md:122)
    - No userspace utilities beyond the kernel.
    - Fix: Port minimal busybox utilities.

31. [ ] **Mount proc/sysfs during live session** (plans.md:123)
    - No proc/sysfs mounting in live mode.
    - Fix: Add proc/sysfs mount support in init scripts.

32. [ ] **Persistent storage detection and handling** (plans.md:124)
    - No persistent storage detection.
    - Fix: Add storage detection and driver loading.

33. [ ] **Read-only root filesystem with overlay** (plans.md:125)
    - No read-only root with overlay support.
    - Fix: Implement overlay filesystem or tmpfs root.

34. [ ] **Hardware detection and driver loading** (plans.md:126)
    - No hardware detection during boot.
    - Fix: Add basic PCI/device detection and driver loading.

### Phase 9: Advanced Features

35. [ ] **USB support (enumeration and storage)** (plans.md:129)
    - No USB stack or drivers.
    - Fix: Add USB enumeration and mass storage support.

36. [ ] **Network stack (TCP/IP minimal)** (plans.md:130)
    - No network stack implemented.
    - Fix: Minimal TCP/IP network stack.

37. [ ] **Shell implementation (bash-like)** (plans.md:131)
    - No user shell exists.
    - Fix: Implement minimal bash-compatible shell.

38. [ ] **Process management (fork, exec, wait)** (plans.md:132)
    - No process management beyond kernel halt.
    - Fix: Add fork/exec/wait PID primitives.

39. [ ] **Memory management (paging, kmalloc)** (plans.md:133)
    - No dynamic memory allocation beyond static arrays.
    - Fix: Implement paging and kmalloc-style allocator.

40. [ ] **Multi-user system with accounts** (plans.md:134)
    - DM has users but no full multi-user system.
    - Fix: Full multi-user system with account management.

41. [ ] **Power management (APM/ACPI basics)** (plans.md:135)
    - No power management support.
    - Fix: Basic APM/ACPI support for sleep/suspend.

### Phase 10: GitHub Actions CI/CD

42. [ ] **Automated kernel build on every push** (plans.md:138)
    - CI builds on push but may not rebuild kernel specifically.
    - Fix: Add kernel-specific build step to CI workflow.

43. [ ] **QEMU emulation tests** (plans.md:139)
    - CI runs QEMU but may not have systematic tests.
    - Fix: Add QEMU emulation test suite to CI.

44. [ ] **Artifact publishing (releases)** (plans.md:140)
    - No release artifact publishing.
    - Fix: Add GitHub Actions release workflow.

45. [ ] **Documentation generation** (plans.md:141)
    - No automated docs generation.
    - Fix: Add docs generation to CI.

46. [ ] **Linting and formatting checks** (plans.md:142)
    - No linting or formatting in CI.
    - Fix: Add clang-format/tidy or custom linting.

47. [ ] **Automated ISO building (if applicable)** (plans.md:143)
    - No ISO building capability.
    - Fix: Add ISO image building if target platform requires it.

## Priority Guide
* --
* **Critical (code bugs)**: Items 1-8 - fix these first as they may cause crashes or incorrect behavior.
* **High (core features)**: Items 9-41 - essential for a functional OS; tackle by phase.
* **Medium (CI/CD)**: Items 42-47 - improve development workflow and release process.
* **Low (polish)**: Any remaining items - nice-to-have improvements.