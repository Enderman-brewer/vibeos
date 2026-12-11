# vibeOS - Plans and Roadmap
* =================================
* PURPOSE: Development roadmap and plan file for vibeOS hobbyist operating system.
* NOTES:  Outlines 10 phases from bootstrap to advanced features.
* JOKE:   *roadmap* - because we needed a map to find our way, but we
*         kept going in circles. (Or maybe that's just the kernel's
*         infinite loop at the end of main. Either way.)
*
* Philosophy: "Very basic" - no over-engineering, no feature bloat.
*           Same principle as vibefs 1's "very basic data correction",
*           TWM's "very basic" window management, Display Engine's "very
*           basic" graphics, DM's "very basic" login, and the OS-wide
*           "excluding the bin" design.
*
*   - Each phase is "very basic" on purpose - no over-engineering.
*   - Same as "EXT4 has no idea what an ELF binary is, same deal
*   with VibeOS" - we're just planning the OS, not building a
*   commercial product.
*   - Separation of concerns: bootloader, kernel, filesystem, DM,
*     display engine, TWM - all separate, all "very basic".
*
* Repository Structure:
*   vibeos/
*   ├── LICENSE          MIT license
*   ├── plans.md         This file - development roadmap
*   ├── README.md        Project overview + "vibe coded" note
*   ├── vibefs-1.md      VibeFS 1 filesystem plan
*   ├── src/
*   │   ├── boot/        Bootloader stub (NASM assembly)
*   │   ├── kernel/      C kernel source + linker script
*   │   ├── graphics     VGA text mode driver
*   │   ├── twm/         Tab Window Manager (tiling)
*   │   ├── display_engine  Custom display engine
*   │   ├── dm/          Display Manager (login screen)
*   │   ├── partitioner  Installation partitioner
*   │   └── live/        Live mode / initramfs scripts
*   ├── tools/
*   │   ├── Makefile     Build orchestration
*   │   └── scripts      Helper utilities
*   ├── .github/
*   │   └── workflows/   CI/CD pipelines
*   └── dist/            Build artifacts (generated)
*
## Development Roadmap

## Overview
**vibeOS** is a hobbyist operating system built with modern tooling and GitHub Actions CI/CD. This repository is **vibe coded** - meaning it's assembled from various sources, tutorials, and AI assistance, respecting all original licenses.

**License**: MIT (see LICENSE file)

## Development Roadmap

### Phase 1: Bootstrap & Build System
- [x] Initialize git repository with MIT license
- [x] Set up GitHub Actions CI/CD pipeline
- [x] Create basic Makefile for build orchestration
- [x] Set up NASM/GCC toolchain for x86_64 development
- [x] Create initial bootloader stub (NASM assembly)

### Phase 2: Kernel Scaffold
- [x] Write minimal C kernel entry point (`kernel.c`)
- [x] Set up kernel.ld linker script
- [x] Implement basic kernel main loop (halt)
- [x] Create basic `printk` functionality
- [x] Add serial port driver (`serial.c`) for headless debugging
- [x] Add milestone prints: `:3` (first major milestone) and `:3c` (biggest milestone - kernel fully operational)
- [x] Set up build pipeline for kernel

### Phase 3: Basic Graphics (VGA Text Mode)
- [x] Implement VGA text mode driver (80x25, colors)
- [x] Add pixel putpixel function for framebuffer support
- [x] Initialize basic framebuffer (EFI/BIOS calls)
- [x] Text rendering with colors and cursor control
- [x] Improve VGA driver with hardware cursor support
- [x] Add software scrolling for text mode
- [x] VGA milestone prints displayed during kernel init

### Phase 4: Tab Window Manager (TWM)
- [x] Create minimal tiling window manager
- [x] Window creation, resizing, moving
- [x] Focus management and border drawing
- [x] Basic layout tiling
- [ ] Expand into proper implementation with virtual surfaces (like Wayland)
- [ ] Add drag-and-drop support
- [ ] Add workspace management
- [ ] Add animation/transparency effects

### Phase 5: Display Engine
- [x] Create custom display engine
- [x] Framebuffer management
- [x] Rectangle drawing, fill operations
- [x] Character and string rendering
- [x] Cursor management
- [x] Add software scrolling
- [ ] Add virtual surface allocation (Wayland-style)
- [ ] Add compositor for window composition
- [ ] Add multi-monitor support
- [ ] Add framebuffer object (FBO) support

### Phase 6: Display Manager (DM) & Login
- [x] Create Display Manager with auto-login support
- [x] User management (add/remove users)
- [x] Auto-login configuration with timeout
- [x] Login screen rendering
- [ ] Multi-user support with persistent accounts
- [ ] Password authentication (hashed)
- [] Graphical session selection
- [ ] Session recovery after crash

### Phase 7: Installation & Partitioner
- [ ] Text-based installer menu (NCURSES or custom)
- [ ] Disk partitioner (fdisk-like functionality)
- [ ] Filesystem creation (ext2/ext4 minimal support)
- [ ] **VibeFS 1 implementation** - padded allocation, recycle bin, URL-style paths
- [ ] Bootloader installation (GRUB stage1/2 or custom)
- [ ] Partition table validation and formatting
- [ ] Post-install configuration wizard

### Phase 8: Live Mode
- [ ] Build RAM disk / initramfs image
- [ ] Live boot menu with boot options
- [ ] Minimal userspace utilities (busybox-like)
- [ ] Mount proc/sysfs during live session
- [ ] Persistent storage detection and handling
- [ ] Read-only root filesystem with overlay
- [ ] Hardware detection and driver loading

### Phase 9: Advanced Features
- [ ] USB support (enumeration and storage)
- [ ] Network stack (TCP/IP minimal)
- [ ] Shell implementation (bash-like)
- [ ] Process management (fork, exec, wait)
- [ ] Memory management (paging, kmalloc)
- [ ] Multi-user system with accounts
- [ ] Power management (APM/ACPI basics)

### Phase 10: GitHub Actions CI/CD
- [ ] Automated kernel build on every push
- [ ] QEMU emulation tests
- [ ] Artifact publishing (releases)
- [ ] Documentation generation
- [ ] Linting and formatting checks
- [ ] Automated ISO building (if applicable)

## Repository Structure
```
vibeos/
├── LICENSE          MIT license
├── plans.md         This file - development roadmap
├── README.md        Project overview + "vibe coded" note
├── vibefs-1.md      VibeFS 1 filesystem plan
├── src/
│   ├── boot/        Bootloader stub (NASM assembly)
│   ├── kernel/      C kernel source + linker script
│   │   ├── kernel.c   Minimal kernel entry point
│   │   ├── kernel.ld  Linker script
│   │   └── serial.c   Serial port driver for COM1
│   ├── graphics     VGA text mode driver
│   ├── twm/         Tab Window Manager (tiling)
│   ├── display_engine  Custom display engine
│   ├── dm/          Display Manager (login screen)
│   ├── partitioner  Installation partitioner
│   └── live/        Live mode / initramfs scripts
├── tools/
│   ├── Makefile     Build orchestration
│   └── scripts      Helper utilities
├── .github/
│   └── workflows/   CI/CD pipelines
└── dist/            Build artifacts (generated)
```

## GitHub Actions Workflows
- `.github/workflows/ci.yml` - Build and test on every push
- `.github/workflows/release.yml` - Publish releases on tags
- `.github/workflows/docs.yml` - Generate and deploy docs

## License Notice
This repository aggregates code from various sources including Enderman-claude and Enderman-breaker projects. All original licenses are respected and noted.

**Design Philosophy Reference**: The "excluding the bin" principle in vibefs 1 is directly inspired by Enderman-claude's shard repository - "EXT4 has no idea what an ELF binary is, same deal with VibeOS". The filesystem manages blocks/allocation/recycle bin, but does NOT interpret executable formats. Binary handling is a separate layer, same as EXT4 + shard.

The core OS development is "vibe coded" - assembled from tutorials, AI assistance, and hobbyist research. Enderman-claude repos (tessera, tesseraOS, shard, oxinit, ember, ember-gfx) provide architectural validation for the design decisions.

## Goals
- Create a functional x86_64 operating system
- Learn low-level systems programming (x86_64, assembly, C)
- Practice modern DevOps (GitHub Actions, CI/CD pipelines)
- Build something shareable for the hobbyist community
- Implement modern display architecture inspired by Wayland
- Support multi-user environments with proper login management
- Add serial port support for headless debugging and diagnostics
- Improve VGA graphics with scrolling and hardware cursor support
- Milestone prints: `:3` (first major milestone) and `:3c` (biggest milestone - kernel fully operational)
- **VibeFS 1 filesystem** - padded allocation, recycle bin, URL-style paths (recbin://, root://)
- **Design philosophy**: "EXT4 has no idea what an ELF binary is, same deal with VibeOS" - filesystem-agnostic binary handling (inspired by Enderman-claude/shard)