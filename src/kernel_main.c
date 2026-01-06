#include "kernel_main.h"

int kernel_main(){

    terminal_init();
    init_protected_mode();
    init_idt();
    terminal_writeString("Hello World!\n");
    terminal_writeString("protected mode set!\n");
    uint32_t a = 1/0; //divided by 0
    terminal_writeString("return!\n");

    while(1);

    return 0;
}