BUILD_MODE ?= DEBUG

ARCH      = i686-elf
CFLAGS    = -c -std=gnu99 -ffreestanding -O0 -Wall -Wextra
LDFLAGS   = -T linker.ld
ASFLAGS   = -f elf32

BOOT_DIR  = boot
SRC_DIR   = src
BUILD_DIR = build
ISO_DIR   = iso
GRUB_DIR  = $(ISO_DIR)/boot/grub

KERNEL    = myos.bin
ISO       = myos.iso

# -------------------------
# Source files
# -------------------------
BOOT_SRCS = $(wildcard $(BOOT_DIR)/*.asm)

KERNEL_C_SRCS = \
	$(SRC_DIR)/kernel_main.c \
	$(SRC_DIR)/vga.c \
	$(SRC_DIR)/utils.c \
	$(SRC_DIR)/gdt/gdt.c \
	$(SRC_DIR)/idt/idt.c

KERNEL_ASM_SRCS = \
	$(SRC_DIR)/gdt/load_gdt.asm \
	$(SRC_DIR)/idt/load_idt.asm
# -------------------------
# Object files
# -------------------------
BOOT_OBJS = $(patsubst $(BOOT_DIR)/%.asm,$(BUILD_DIR)/%.o,$(BOOT_SRCS))

KERNEL_C_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(KERNEL_C_SRCS))
KERNEL_ASM_OBJS = $(patsubst $(SRC_DIR)/%.asm,$(BUILD_DIR)/%.o,$(KERNEL_ASM_SRCS))

KERNEL_OBJS = $(KERNEL_C_OBJS) $(KERNEL_ASM_OBJS)

ALL_OBJS = $(BOOT_OBJS) $(KERNEL_OBJS)

# -------------------------
# Targets
# -------------------------

ifeq ($(BUILD_MODE), DEBUG)
	CFLAGS += -g
	ASFLAGS += -g
else
	CFLAGS +=
	ASFLAGS +=
endif

all: $(BUILD_DIR) $(BUILD_DIR)/$(KERNEL) iso

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/gdt
	mkdir -p $(BUILD_DIR)/idt

# -------------------------
# Compile rules
# -------------------------
$(BUILD_DIR)/%.o: $(BOOT_DIR)/%.asm
	nasm $(ASFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(ARCH)-gcc $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	nasm $(ASFLAGS) $< -o $@

# -------------------------
# Link
# -------------------------
$(BUILD_DIR)/$(KERNEL): $(ALL_OBJS)
	$(ARCH)-ld $(LDFLAGS) -o $@ \
	$(BUILD_DIR)/multiboot.o \
	$(BUILD_DIR)/loader.o \
	$(filter-out $(BOOT_OBJS),$(ALL_OBJS))

# -------------------------
# ISO
# -------------------------
iso: $(BUILD_DIR)/$(KERNEL) | $(GRUB_DIR)
	cp $< $(ISO_DIR)/boot/$(KERNEL)
	cp $(BOOT_DIR)/grub.cfg $(GRUB_DIR)/grub.cfg
	grub-mkrescue -o $(BUILD_DIR)/$(ISO) $(ISO_DIR)

$(GRUB_DIR):
	mkdir -p $(GRUB_DIR)

run: all
	qemu-system-i386 -cdrom $(BUILD_DIR)/$(ISO)

debug-run: all
	qemu-system-i386 -s -S -kernel $(BUILD_DIR)/$(KERNEL)

clean:
	rm -rf $(BUILD_DIR) $(ISO_DIR)
