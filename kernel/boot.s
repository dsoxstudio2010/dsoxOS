section .text
global _start

_start:
    mov esp, stack_top
    extern kernel_main
    call kernel_main
    cli
.halt:
    hlt
    jmp .halt

section .bss
align 4
stack_bottom:
    resb 16384
stack_top:
