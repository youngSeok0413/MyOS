#include "vga.h"

size_t terminal_row;
size_t terminal_col;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

static uint8_t vga_color(enum vga_color fg, enum vga_color bg){
    return fg | bg << 4;
}

static uint16_t vga_char(unsigned char uc, uint8_t color){
    return (uint16_t) uc | (uint16_t) color << 8;
}

size_t strlen(const char* str){
    size_t len = 0;
    while(str[len]){
        len++;
    }

    return len;
}

void terminal_init(){
    terminal_row = 0;
    terminal_col = 0;
    terminal_color = vga_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

    for(size_t y = 0; y < VGA_HEIGHT; y++){
        for(size_t x = 0; x < VGA_WIDTH; x++){
            terminal_buffer[x + y * VGA_WIDTH] = vga_char(' ', terminal_color);
        }
    }
}

void terminal_setFgColor(enum vga_color fg){
    terminal_color &= 0xF0;
    terminal_color |= fg; 
}

void terminal_setBgColor(enum vga_color bg){
    terminal_color &= 0x0F;
    terminal_color |= (bg << 4);
}

void terminal_putChar(const char c, uint8_t color){
    switch (c)
    {
    case '\n':
        terminal_row = 0;
        terminal_col += 1;
        break;
    
    default:
        if(terminal_row < VGA_WIDTH){
            terminal_buffer[terminal_row + VGA_WIDTH*terminal_col] = vga_char(c, color);
            terminal_row++;
        }
        else{
            terminal_row = 0;
            terminal_col++;
            terminal_buffer[terminal_row + VGA_WIDTH*terminal_col] = vga_char(c, color);
        }
    }
}

void terminal_write(const char* str, uint8_t color){
    while(*str){
        terminal_putChar(*(str++), color);
    }
}

void terminal_writeString(const char* str){
    terminal_write(str, terminal_color);
}
