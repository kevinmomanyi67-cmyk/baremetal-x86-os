bits 32
section .text
    align 4
    dd 0x1BADB002              ; Multiboot magic number
    dd 0x00                    ; Flags
    dd - (0x1BADB002 + 0x00)   ; Checksum

global _start
extern kmain                   ; Calls kmain in kernel.c

_start:
    cli                        ; Disable interrupts
    call kmain
.halt:
    hlt
    jmp .halt