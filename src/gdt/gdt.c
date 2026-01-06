#include "gdt.h"
#include "../vga.h"
#include "../utils.h"

extern void load_gdt(uint32_t ptr);
extern void tss_flush(uint32_t index);

GDT_entry   gdt_entries[GDT_ENTRIES_NUM];
GDT_ptr     gdt_descriptor;
TSS_entry   tss_entry;

extern void* stack_top; // label이 어떻게 보이는지 연구 필요
void init_protected_mode() {
    
    set_gdt_descriptor();

    set_gdt_entry(0, 0x00000000, 0x00000, 0x00, 0x0); // Null Descriptor
    set_gdt_entry(1, 0x00000000, 0xFFFFF, 0x9A, 0xC); // Kernel Mode Code Segment
    set_gdt_entry(2, 0x00000000, 0xFFFFF, 0x92, 0xC); // Kernel Mode Data Segment
    set_gdt_entry(3, 0x00000000, 0xFFFFF, 0xFA, 0xC); // User Mode Code Segment
    set_gdt_entry(4, 0x00000000, 0xFFFFF, 0xF2, 0xC); // User Mode Data Segment
    
    uint32_t kernel_stack_top = (uint32_t)stack_top;
    set_tss(5, 0x10, kernel_stack_top);

    load_gdt((uint32_t)&gdt_descriptor);
    tss_flush(5 << 3);
}

void set_gdt_entry(int index, uint32_t base, uint32_t limit, 
    uint8_t access, uint8_t flags) {
    gdt_entries[index].limit = limit & 0xFFFF;
    gdt_entries[index].base_low = base & 0xFFFF;
    gdt_entries[index].base_mid = (base >> 16) & 0xFF;
    gdt_entries[index].base_high = (base >> 24) & 0xFF;
    gdt_entries[index].access = access;
    gdt_entries[index].limit_and_flags = ((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4);
}

void set_gdt_descriptor(){
    gdt_descriptor.size = GDT_ENTRIES_NUM * sizeof(GDT_entry) -1;
    gdt_descriptor.gdt_address = (uint32_t)gdt_entries;
}

void set_tss(uint32_t num, uint16_t ss0, uint32_t esp0) {
    memset(&tss_entry, 0, sizeof(TSS_entry));
    set_gdt_entry(num, (uint32_t)&tss_entry, sizeof(tss_entry)-1, 0x89, 0x0); // User Mode Data Segment
    tss_entry.ss0 = ss0;
    tss_entry.esp0 = esp0;

    tss_entry.cs = 0x08;
    tss_entry.ss = tss_entry.ds = tss_entry.es = tss_entry.fs = tss_entry.gs = 0x10;
    tss_entry.iomap_base = sizeof(tss_entry) - 1;
}

//tss부터 다시(asm 문법 확인, 레지스터 쪽, tss 정의 확인)