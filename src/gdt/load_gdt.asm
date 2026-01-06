global load_gdt
load_gdt:
    mov  eax, [esp + 4] 
    lgdt [eax]         ; load gdt

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov eax, cr0
    or  eax, 0x1
    mov cr0, eax

    jmp 0x08:.flush_segments

.flush_segments:
    ret

global tss_flush
tss_flush:
    mov eax, [esp + 4]
    ltr ax
    ret