# VibeFS 1 Plan
* =================================
* PURPOSE: Plan file for VibeFS 1, the first version of the VibeOS filesystem.
* NOTES:  Designed with Linux compatibility (excluding binary handling)
*         and a custom URL-style path scheme. Features recycle bin,
*         padded allocation inspired by EXT, and very basic data correction.
* JOKE:   *fs* - because every good filesystem needs an acronym, right?
*       (We considered FAT, but that's just a file allocation table,
*        not a fish. And ext? That's just a prefix. So we went with
*        VibeFS. Vibe. Get it? No? Moving on.)
*
* Design Philosophy: "EXT4 has no idea what an ELF binary is, same deal
* with VibeOS". The filesystem manages blocks/allocation/recycle bin,
* but does NOT interpret executable formats. Binary handling is a
* separate layer, same as EXT4 + shard design.
*
* Philosophy: "Very basic" - same principle as the OS-wide design.
* - Block allocation: padded from EXT (ext1-ext4).
* - Recycle bin: built-in with limited Linux support.
* - Path scheme: URL-style with recbin:// and root://.
* - Binary interpretation: EXCLUDED (same as EXT4 + shard).
* - Data correction: very basic, no overhead.
*
* Philosophy: "Very basic" - same as the OS-wide design.
* - Block allocation: padded from EXT (ext1-ext4).
* - Recycle bin: built-in with limited Linux support.
* - Path scheme: URL-style with recbin:// and root://.
* - Binary interpretation: EXCLUDED (same as EXT4 + shard).
* - Data correction: very basic, no overhead.
*
## Overview
VibeFS 1 is the first version of the VibeOS filesystem, designed with Linux compatibility (excluding binary handling) and a custom URL-style path scheme. The filesystem features a built-in recycle bin, padded allocation inspired by EXT, and a design philosophy that explicitly does NOT interpret executable binaries.

## Overview
VibeFS 1 is the first version of the VibeOS filesystem, designed with Linux compatibility (excluding binary handling) and a custom URL-style path scheme. The filesystem features a built-in recycle bin, padded allocation inspired by EXT, and a design philosophy that explicitly does NOT interpret executable binaries.

## Design Philosophy: "EXT4 has no idea what an ELF binary is"

This is the core principle of vibefs 1, validated by **Enderman-claude's shard** repository:

> **"EXT4 has no idea what an ELF binary is, same deal with VibeOS"**

The **shard** repository (Enderman-claude) provides:
- **Native binary format for tesseraOS**
- **Plain ELF64 loader**
- **Filesystem-agnostic** binary handling

This means:
- **vibefs 1** handles: block allocation, recycle bin, path scheme, data correction
- **vibefs 1 does NOT handle**: ELF binary interpretation, executable format understanding
- **Same as EXT4**: The filesystem manages blocks, not executables
- **Binary format is separate layer** - handled by tools like shard's ELF64 loader, not the filesystem

## Path Scheme
- VibeOS uses URL-style paths with forward slashes
- Format: `thing://` followed by anything except `/`
- Available schemes:
  - `recbin://` - recycle bin (limited Linux support)
  - `root://` - filesystem root
- After the scheme, forward slashes separate path components

## Design Goals
- **Linux compatibility** in all aspects except binary handling
- **Filesystem-agnostic binary handling** - validated by shard/Enderman-claude
- **Padded allocation** from EXT filesystem family (ext1-ext4)
- Accounting for Windows defrag behavior with padded blocks
- **Very basic data correction** - fundamental integrity without overhead
- **Built-in recycle bin** - "recycle bin" with limited Linux support
- **Custom URL-style paths** - `thing://` scheme with `recbin://` and `root://`
- **EXCLUDE binary interpretation** - same principle as EXT4 + shard design

## Path Examples
- `root:///` - filesystem root
- `recbin://john/` - user john's recycle bin (limited Linux support)
- `recbin:///` - default recycle bin (USERNAME placeholder)
- `bin/path/user/john/` - per-user bin directory (OS-level, not FS-level)
- Standard forward slash paths after the scheme

## Block Allocation
- **Padded allocation from EXT** - blocks include padding for growth
- Reserved blocks have padding to allow room to grow
- This design accommodates future expansion and defrag behavior expectations

## Recycle Bin
- Built-in deleted file recovery mechanism
- Path scheme: `recbin://USERNAME/` for user-specific bins
- **Limited Linux support** - the recycle bin has limited interoperability with standard Linux tools and desktop environments (same principle as EXT4's binary exclusion)
- Default per-user widget: `recbin://USERNAME/` where USERNAME is a placeholder
- Files deleted to the recycle bin are not immediately permanently erased

## Implementation Priority
1. Block allocation with padding for growth
2. Recycle bin built-in (`recbin://` scheme)
3. **Filesystem-agnostic binary handling** - validated by Enderman-claude/shard: "EXT4 has no idea what an ELF binary is, same deal with VibeOS"
4. URL-style path scheme integration (`thing://`)
5. Very basic data correction without overhead

## Enderman-claude Repo References
- **tessera**: Original x86_64 UEFI kernel, built from submodules (C)
- **tesseraOS**: full OS built from the tessera kernel and other components (C)
- **shard**: native binary format for tesseraOS, with a plain ELF64 loader (C) - **validates the "excluding the bin" philosophy**
- **oxinit**: A PID 1 init that is production ready and deliberately not production ready (Ada)
- **ember**: Python-flavored, statically typed language that compiles to native x86-64 assembly (Python)
- **ember-gfx**: 2D graphics stack (X11, Win32, headless) for Ember and C (C)

## References
- Linked from main `plans.md` roadmap
- Design philosophy validated by Enderman-claude/shard repo
- Recycle bin: built-in deleted file recovery with limited Linux support
- Block allocation: inspired by EXT filesystem family (ext1-ext4)
- "Excluding the bin": Same principle as EXT4 + shard - filesystem doesn't interpret ELF binaries
- URL path scheme: VibeOS custom implementation
- Data correction: very basic, no overhead