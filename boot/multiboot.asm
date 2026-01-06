MAGIC equ 0x1BADB002
FLAGS equ (1 << 1 | 1 << 0)
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot:
    align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM