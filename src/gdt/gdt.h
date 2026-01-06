#include <stdint.h>

#define GDT_ENTRIES_NUM 6

typedef struct {
  uint16_t limit;
  uint16_t base_low;
  uint8_t base_mid;
  uint8_t access;
  uint8_t limit_and_flags;
  uint8_t base_high;
} __attribute__((packed)) GDT_entry;

typedef struct {
  uint16_t size;
  uint32_t gdt_address;
} __attribute__((packed)) GDT_ptr;

typedef struct {
    uint32_t prev_tss;
    uint32_t esp0;
    uint16_t ss0;
    uint16_t _pad0;
    uint32_t esp1;
    uint16_t ss1;
    uint16_t _pad1;
    uint32_t esp2;
    uint16_t ss2;
    uint16_t _pad2;
    uint32_t cr3;
    uint32_t eip;
    uint32_t eflags;
    uint32_t eax, ecx, edx, ebx;
    uint32_t esp, ebp, esi, edi;
    uint16_t es; uint16_t _pad3;
    uint16_t cs; uint16_t _pad4;
    uint16_t ss; uint16_t _pad5;
    uint16_t ds; uint16_t _pad6;
    uint16_t fs; uint16_t _pad7;
    uint16_t gs; uint16_t _pad8;
    uint16_t ldt; uint16_t _pad9;
    uint16_t trap;
    uint16_t iomap_base;
} __attribute__((packed)) TSS_entry;


void init_protected_mode();
void set_gdt_entry(int index, uint32_t base, uint32_t limit, uint8_t access,
                   uint8_t flags);
void set_gdt_descriptor();
void set_tss(uint32_t num, uint16_t ss0, uint32_t esp0);
