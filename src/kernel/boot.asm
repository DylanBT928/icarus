; constants
MAGIC equ 0xE85250D6 ; Multiboot2
ARCHITECTURE equ 0 ; x86
HEADER_LENGTH equ multiboot_header_end - multiboot_header
CHECKSUM equ -(MAGIC + ARCHITECTURE + HEADER_LENGTH)

; declare a Multiboot2 header and mark the program as a kernel
section .multiboot progbits alloc align=8

; TODO: Switch to 32 bit protected mode from start and support EFI and BIOS
; See: www.gnu.org/software/grub/manual/multiboot2/multiboot.html#Header-layout
multiboot_header:

    ; Multiboot2 header tag
    dd MAGIC
    dd ARCHITECTURE
    dd HEADER_LENGTH
    dd CHECKSUM

    ; framebuffer tag of Multiboot2 header
    align 8
    dw 5   ; type
    dw 0   ; flags
    dd 20  ; size
    dd 800 ; width
    dd 600 ; height
    dd 32  ; depth
    
    ; Multiboot2 end tag
    align 8
    dw 0
    dw 0
    dd 8

multiboot_header_end:


; explicitly allocates stack because multiboot2 does not provide one
section .bss
align   16

stack_bottom:
resb 16384 ; 16 KiB

stack_top:

section .text
bits 32
global  _start:function (_start.end - _start)

_start:
    mov esp, stack_top

    extern kernel_main
    call kernel_main

    ; if kernel_main returns (bad), fall back to hlt loop
    cli

.hang: hlt
    jmp .hang
.end:
