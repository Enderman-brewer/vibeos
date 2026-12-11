# vibeOS - Plans and Roadmap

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
- [ ] Write minimal C kernel entry point (`kernel.c`)
- [ ] Set up kernel.ld linker script
- [ ] Implement basic kernel main loop (halt)
- [ ] Create basic `printk` functionality
- [ ] Set up CMake or simple build pipeline for kernel

### Phase 3: Basic Graphics (VGA Text Mode)
- [ ] Implement VGA text mode driver (80x25, colors)
- [ ] Add pixel putpixel function for framebuffer support
- [ ] Initialize basic framebuffer (EFI/BIOS calls)
- [ ] Text rendering with colors and cursor control

### Phase 4: Installation & Partitioner
- [ ] Text-based installer menu (NCURSES or custom)
- [ ] Disk partitioner (fdisk-like functionality)
- [ ] Filesystem creation (ext2/ext4 minimal support)
- [ ] Bootloader installation (GRUB stage1/2 or custom)
- [ ] Partition table validation and formatting

### Phase 5: Live Mode
- [ ] Build RAM disk / initramfs image
- [ ] Live boot menu with boot options
- [ ] Minimal userspace utilities (busybox-like)
- [ ] Mount proc/sysfs during live session
- [ ] Persistent storage detection and handling

### Phase 6: Advanced Features
- [ ] USB support (enumeration and storage)
- [ ] Network stack (TCP/IP minimal)
- [ ] Shell implementation (bash-like)
- [ ] Process management (fork, exec, wait)
- [ ] Memory management (paging, kmalloc)

### Phase 7: GitHub Actions CI/CD
- [ ] Automated kernel build on every push
- [ ] QEMU emulation tests
- [ ] Artifact publishing (releases)
- [ ] Documentation generation
- [ ] Linting and formatting checks

## Repository Structure
```
vibeos/
├── LICENSE          MIT license
├── plans.md         This file - development roadmap
├── README.md        Project overview + "vibe coded" note
├── src/
│   ├── boot/        Bootloader stub (NASM)
│   ├── kernel/      C kernel source
│   ├── graphics/    VGA/framebuffer drivers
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
This repository aggregates code from various sources including Enderman-claude and Enderman-breaker projects. All original licenses are respected and noted. The core OS development is "vibe coded" - assembled from tutorials, AI assistance, and hobbyist research.

## Goals
- Create a functional x86_64 operating system
- Learn low-level systems programming
- Practice modern DevOps (GitHub Actions, CI/CD)
- Build something shareable for the hobbyist community