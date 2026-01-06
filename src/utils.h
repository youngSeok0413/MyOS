#pragma once

#include <stddef.h>
#include <stdint.h>

void* memset(void* ptr, int value, size_t num);
void outPortB(uint16_t port, uint8_t value);
char inPortB(uint16_t port);

typedef struct {
    uint32_t cr2;
    uint32_t ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, csm, eflags;
} InterruptRegisters;