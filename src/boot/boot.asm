[BITS 16]
[ORG 0x0000]

start:
    ; Set up stack
    mov ax, 0x07C0      ; segment where we're loaded
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; Print "Hello, World!" to screen
    mov si, hello_msg
    call print_string

    ; Infinite loop - wait for BIOS services
    jmp $

print_string:
    ; Teletype output - output character in AL
    mov ah, 0x0E        ; BIOS teletype function
    int 0x10
    ret

hello_msg:
    db "Hello, vibeOS!", 0

; Pad boot sector to exactly 512 bytes, with magic at end
times 510 - ($ - $$) db 0
dw 0xAA55