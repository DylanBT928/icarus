; constants
    MAGIC equ 0xE85250D6               ; Multiboot2
    ARCHITECTURE equ 0                 ; x86
    HEADER_LENGTH equ multiboot_header_end - multiboot_header
    CHECKSUM equ -(MAGIC + ARCHITECTURE + HEADER_LENGTH)

; declare a Multiboot2 header and mark the program as a kernel
    section .multiboot progbits alloc align=8

multiboot_header:

; Multiboot2 header tag
    dd MAGIC
    dd ARCHITECTURE
    dd HEADER_LENGTH
    dd CHECKSUM

; framebuffer tag of Multiboot2 header
    align 8
    dw 5                               ; type
    dw 0                               ; flags
    dd 20                              ; size
    dd 800                             ; width
    dd 600                             ; height
    dd 32                              ; depth

; Multiboot2 end tag
    align 8
    dw 0
    dw 0
    dd 8

multiboot_header_end:

; explicitly allocates stack because multiboot2 does not provide one
    section .bss
    align 16

boot_magic:
    resd 1
boot_info:
    resd 1

stack_bottom:
    resb 16384                         ; 16 KiB

stack_top:

alignb 4096
pml4:       resq 512
pdpt:       resq 512
pdts:       resq 4 * 512
tables_end:

    section .text
    bits 32
    global _start:function (_start.end - _start)

_start:
    cli
    cld
    mov esp, stack_top

    mov [boot_magic], eax              ; Save GRUB's handoff
    mov [boot_info], ebx

    mov eax, 0x80000000
    cpuid                              ; EAX = highest extended CPUID leaf
    cmp eax, 0x80000001
    jb .no_long_mode

    mov eax, 0x80000001
    cpuid
    test edx, 1 << 29                  ; Check for long-mode support
    jnz .long_mode_supported

.no_long_mode:
    hlt
    jmp .no_long_mode

.long_mode_supported:

; Clear the tables

    PAGE_FLAGS equ 0x03             ; present | writable
    LARGE_PAGE equ 1 << 7
    LARGE_PAGE_SIZE equ 2 * 1024 * 1024

; zero the tables, including the high half of every entry
    xor eax, eax
    mov edi, pml4
    mov ecx, (tables_end - pml4) / 4
    rep stosd

    mov dword [pml4],    pdpt + PAGE_FLAGS
    mov dword [pdpt],      pdts + PAGE_FLAGS
    mov dword [pdpt + 8],  pdts + 4096 + PAGE_FLAGS
    mov dword [pdpt + 16], pdts + 8192 + PAGE_FLAGS
    mov dword [pdpt + 24], pdts + 12288 + PAGE_FLAGS

; map the first 4 GiB so the 32-bit boot info pointer stays readable
    mov edi, pdts
    mov ebx, PAGE_FLAGS | LARGE_PAGE
    mov ecx, 4 * 512
.map_page:
    mov [edi], ebx
    add ebx, LARGE_PAGE_SIZE
    add edi, 8
    loop .map_page

    mov eax, pml4
    mov cr3, eax

; enable physical address extension paging
    CR4_PAE_ENABLE equ 1 << 5

    mov eax, cr4
    or eax, CR4_PAE_ENABLE
    mov cr4, eax

; set Long Mode bit
    EFER_MSR equ 0xC0000080
    EFER_LM_ENABLE equ 1 << 8

    mov ecx, EFER_MSR
    rdmsr
    or eax, EFER_LM_ENABLE
    wrmsr

; enable paging and protected mode
    CR0_PM_ENABLE equ 1 << 0
    CR0_PG_ENABLE equ 1 << 31

    mov eax, cr0
    or eax, CR0_PG_ENABLE | CR0_PM_ENABLE ; ensuring that PM is set will allow for jumping
; from real mode to compatibility mode directly
    mov cr0, eax

; Set up Global Descriptor Table
; Access bits
    PRESENT        equ 1 << 7
    NOT_SYS        equ 1 << 4
    EXEC           equ 1 << 3
    DC             equ 1 << 2
    RW             equ 1 << 1
    ACCESSED       equ 1 << 0

; Flags bits
    GRAN_4K       equ 1 << 7
    SZ_32         equ 1 << 6
    LONG_MODE     equ 1 << 5

; load GDT and jump to real mode 64
    lgdt [GDT.Pointer]
    jmp GDT.Code:Realm64

bits 64

VGA_TEXT_BUFFER_ADDR equ 0xb8000
COLS equ 80
ROWS equ 25
BYTES_PER_CHARACTER equ 2
VGA_TEXT_BUFFER_SIZE equ BYTES_PER_CHARACTER * COLS * ROWS

Realm64:
    cli                           ; the code would probably be more reliable if you did this
                                  ; before even switching from real mode
    mov ax, GDT.Data
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov rdi, VGA_TEXT_BUFFER_ADDR
    mov rax, 0
    mov rcx, VGA_TEXT_BUFFER_SIZE / 8
    rep stosq

    ; return magic GRUB values to proper registers
    lea rsp, [rel stack_top]
    and rsp, -16
    mov edi, [rel boot_magic]
    mov esi, [rel boot_info]

    extern kernel_main
    call kernel_main

; if kernel_main returns (bad), fall back to hlt loop
    cli

.hang:
    hlt
    jmp .hang

_start.end:

section .rodata
align 8

GDT:
    .Null: equ $ - GDT
        dq 0
    .Code: equ $ - GDT
        .Code.limit_lo: dw 0xffff
        .Code.base_lo: dw 0
        .Code.base_mid: db 0
        .Code.access: db PRESENT | NOT_SYS | EXEC | RW
        .Code.flags: db GRAN_4K | LONG_MODE | 0xF   ; Flags & Limit (high, bits 16-19)
        .Code.base_hi: db 0
    .Data: equ $ - GDT
        .Data.limit_lo: dw 0xffff
        .Data.base_lo: dw 0
        .Data.base_mid: db 0
        .Data.access: db PRESENT | NOT_SYS | RW
        .Data.Flags: db GRAN_4K | SZ_32 | 0xF       ; Flags & Limit (high, bits 16-19)
        .Data.base_hi: db 0
    .Pointer:
        dw $ - GDT - 1
        dq GDT
