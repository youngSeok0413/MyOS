#include "idt.h"
#include "../utils.h"
#include "../vga.h"

IDT_entry __attribute__((aligned(0x10)))  idt_entries[256];
IDT_ptr                                   idtr;

extern void idt_flush(uint32_t);
void init_idt(){
    idtr.limit = sizeof(IDT_entry) * 256 - 1;
    idtr.base = (uint32_t)idt_entries;

    memset(idt_entries, 0, sizeof(IDT_entry) * 256);

    set_idt_gate(0, isr0, 0x08, 0x8E);
    set_idt_gate(1, isr1, 0x08, 0x8E);
    set_idt_gate(2, isr2, 0x08, 0x8E);
    set_idt_gate(3, isr3, 0x08, 0x8E);
    set_idt_gate(4, isr4, 0x08, 0x8E);
    set_idt_gate(5, isr5, 0x08, 0x8E);
    set_idt_gate(6, isr6, 0x08, 0x8E);
    set_idt_gate(7, isr7, 0x08, 0x8E);
    set_idt_gate(8, isr8, 0x08, 0x8E);
    set_idt_gate(9, isr9, 0x08, 0x8E);
    set_idt_gate(10, isr10, 0x08, 0x8E);
    set_idt_gate(11, isr11, 0x08, 0x8E);
    set_idt_gate(12, isr12, 0x08, 0x8E);
    set_idt_gate(13, isr13, 0x08, 0x8E);
    set_idt_gate(14, isr14, 0x08, 0x8E);
    set_idt_gate(15, isr15, 0x08, 0x8E);
    set_idt_gate(16, isr16, 0x08, 0x8E);
    set_idt_gate(17, isr17, 0x08, 0x8E);
    set_idt_gate(18, isr18, 0x08, 0x8E);
    set_idt_gate(19, isr19, 0x08, 0x8E);
    set_idt_gate(20, isr20, 0x08, 0x8E);
    set_idt_gate(21, isr21, 0x08, 0x8E);
    set_idt_gate(22, isr22, 0x08, 0x8E);
    set_idt_gate(23, isr23, 0x08, 0x8E);
    set_idt_gate(24, isr24, 0x08, 0x8E);
    set_idt_gate(25, isr25, 0x08, 0x8E);
    set_idt_gate(26, isr26, 0x08, 0x8E);
    set_idt_gate(27, isr27, 0x08, 0x8E);
    set_idt_gate(28, isr28, 0x08, 0x8E);
    set_idt_gate(29, isr29, 0x08, 0x8E);
    set_idt_gate(30, isr30, 0x08, 0x8E);
    set_idt_gate(31, isr31, 0x08, 0x8E);

    set_idt_gate(32, irq0, 0x08, 0x8E);
    set_idt_gate(33, irq1, 0x08, 0x8E);
    set_idt_gate(34, irq2, 0x08, 0x8E);
    set_idt_gate(35, irq3, 0x08, 0x8E);
    set_idt_gate(36, irq4, 0x08, 0x8E);
    set_idt_gate(37, irq5, 0x08, 0x8E);
    set_idt_gate(38, irq6, 0x08, 0x8E);
    set_idt_gate(39, irq7, 0x08, 0x8E);
    set_idt_gate(40, irq8, 0x08, 0x8E);
    set_idt_gate(41, irq9, 0x08, 0x8E);
    set_idt_gate(42, irq10, 0x08, 0x8E);
    set_idt_gate(43, irq11, 0x08, 0x8E);
    set_idt_gate(44, irq12, 0x08, 0x8E);
    set_idt_gate(45, irq13, 0x08, 0x8E);
    set_idt_gate(46, irq14, 0x08, 0x8E);
    set_idt_gate(47, irq15, 0x08, 0x8E);

    set_idt_gate(128, isr128, 0x08, 0x8E); //System calls
    set_idt_gate(177, isr177, 0x08, 0x8E); //System calls

    idt_flush((uint32_t)&idtr);
}

void set_idt_gate(int num, void (*base)(void), uint16_t sel, uint8_t flags){
    idt_entries[num].base_low = (uint32_t)base & 0xFFFF;
    idt_entries[num].sel  = sel;
    idt_entries[num].flags = flags;
    idt_entries[num].base_high = (uint32_t)base >> 0x10;
}

char* exception_messages[]= {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Into Detected Overflow",
    "Out of Bounds",
    "Invalid Opcode",
    "No Coprocessor",
    "Double fault",
    "Coprocessor Segment Overrun",
    "Bad TSS",
    "Segment not present",
    "Stack fault",
    "General protection fault",
    "Page fault",
    "Unknown Interrupt",
    "Coprocessor Fault",
    "Alignment Fault",
    "Machine Check", 
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved"
};

/**isr handler */
void isr_handler(InterruptRegisters* regs){
    if(regs->int_no < 32){
        terminal_writeString(exception_messages[regs->int_no]);
        terminal_writeString("\n");
        terminal_writeString("Exception! System Halted\n");
        while(1);
    }
}

void* irq_routines[16] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};

/**irq handler */
void irq_install_handler(int irq, void (*handler)(InterruptRegisters* regs)){
    irq_routines[irq] = handler;
}

void irq_uninstall_handler(int irq){
    irq_routines[irq] = 0;
}

void irq_handler(InterruptRegisters* regs){
    void (*handler)( InterruptRegisters *regs);

    handler = irq_routines[regs->int_no -32];
    
    if (handler){
        handler(regs);
    }

    if (regs->int_no >= 40){
        outPortB(0xA0, 0x20); //second PIC
    }

    outPortB(0x20,0x20); //first PIC
}

