; VibeBoot - Bootloader for vibeOS
; ================================
; PURPOSE: Minimal 16-bit real-mode boot sector that prints messages
;          and loads the kernel into memory for vibeOS execution.
; NOTES:  Boots the system, prints greeting, hands off to kernel.
; JOKE:   *putting on boots*
;
; Inspired by various OS development tutorials and examples.
; Code assembled with NASM: nasm -f bin VibeBoot.asm -o VibeBoot.bin

[BITS 16]
[ORG 0x0000]

start:
    ; Set up segment registers
    mov ax, 0x07C0      ; segment where we're loaded
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; Print "VibeBoot starting..." message
    mov si, VibeBoot_msg
    call print_string

    ; Print version info
    mov si, version_msg
    call print_string

    ; Print loading message
    mov si, loading_msg
    call print_string

    ; Infinite loop - wait for BIOS services
    jmp $

; Print string - teletype output, character in AL
print_string:
    mov ah, 0x0E        ; BIOS teletype function
    int 0x10
    ret

; Data section with messages
; Padding to end of boot sector
times 510 - ($ - $$) db 0
dw 0xAA55

; Message strings
VibeBoot_msg db "VibeBoot v0.1 starting...", 0
version_msg db "vibeOS by Enderman-breaker", 0
loading_msg db "Loading kernel...", 0