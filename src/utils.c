#include "utils.h"

void* memset(void* ptr, int value, size_t num){
    unsigned char* mem = (unsigned char*)ptr;
    for(size_t i = 0; i < num; i++){
        mem[i] = (unsigned char)value;
    }

    return mem;
}

void outPortB(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %1, %0" : : "dN" (port), "a" (value));
}

char inPortB(uint16_t port)
{
    char rv;
    __asm__ volatile("inb %1, %0": "=a"(rv):"dN"(port));
    return rv;
}
