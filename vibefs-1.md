# VibeFS 1 Plan

## Overview
VibeFS 1 is the first version of the VibeOS filesystem, designed with Linux compatibility (excluding recycle bin handling) and a custom URL-style path scheme. The filesystem features a built-in recycle bin with limited Linux support, and a custom path scheme for resource access.

## Path Scheme
- VibeOS uses URL-style paths with forward slashes
- Format: `thing://` followed by anything except `/`
- Available schemes:
  - `recbin://` - recycle bin (limited Linux support)
  - `root://` - filesystem root
- After the scheme, forward slashes separate path components

## Design Goals
- **Linux compatibility** in all aspects except recycle bin handling
- **Recycle bin built-in** - deleted file recovery mechanism
- **Limited Linux support** - recycle bin has limited interoperability with standard Linux tools
- **Very basic data correction** - fundamental integrity checks without overhead
- **Padded allocation** from EXT filesystem family (ext1-ext4)
- Accounting for block growth with reserved blocks containing padding
- **Custom URL-style paths** - `thing://` scheme with `recbin://` and `root://` after the colon

## Path Examples
- `root:///` - filesystem root
- `recbin://john/` - user john's recycle bin (limited Linux support)
- `recbin:///` - default recycle bin
- Standard forward slash paths after the scheme

## Block Allocation
- **Padded allocation from EXT** - blocks include padding for growth
- Reserved blocks have padding to allow room to grow
- This design accommodates future expansion and defrag behavior expectations

## Recycle Bin
- Built-in deleted file recovery mechanism
- Path scheme: `recbin://USERNAME/` for user-specific bins
- **Limited Linux support** - the recycle bin has limited interoperability with standard Linux tools and desktop environments
- Default per-user widget: `recbin://USERNAME/` where USERNAME is a placeholder
- Files deleted to the recycle bin are not immediately permanently erased

## Implementation Priority
1. Block allocation with padding for growth
2. Recycle bin built-in (`recbin://` scheme)
3. **Limited Linux compatibility** - recycle bin has limited interoperability
4. URL-style path scheme integration (`thing://`)
5. Basic data correction without overhead

## References
- Linked from main `plans.md` roadmap
- Recycle bin: built-in deleted file recovery with limited Linux support
- URL path scheme: VibeOS custom implementation
- Block allocation: inspired by EXT filesystem family (ext1-ext4)
- Data correction: very basic, no overhead