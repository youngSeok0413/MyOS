section .text
extern kernel_main
global _start
_start:
    mov eax, stack_top
    mov esp, eax 
    call kernel_main
    cli
kernel_hlt:
    hlt
    jmp kernel_hlt

section .bss
global stack_top
global stack_bottom             ; global 선언 필요(외부에서 사용하려면)
stack_bottom:
resb 8192                       ;8KB for stack
stack_top: