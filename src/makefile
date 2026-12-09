# Makefile pro Limine-based build
ASM = nasm
CC = x86_64-linux-gnu-gcc
LD = x86_64-linux-gnu-ld
OBJCOPY = x86_64-linux-gnu-objcopy

BUILD_DIR = build
KERNEL_ELF = $(BUILD_DIR)/kernel.elf
ISO = $(BUILD_DIR)/mados.iso
LIMINE_DEPLOY = $(BUILD_DIR)/limine-deploy

CFLAGS = -ffreestanding -nostdlib -Wall -Wextra -O2 -g \
         -mno-red-zone -mcmodel=large -fno-pic -I../include
LDFLAGS = -T linker.ld -nostdlib -z max-page-size=0x1000

all: $(ISO)

# Kompilace kernel.asm -> kernel.o
$(BUILD_DIR)/kernel.o: kernel/kernel.asm
	mkdir -p $(BUILD_DIR)
	$(ASM) -f elf64 $< -o $@

# Kompilace kmain.c -> kmain.o
$(BUILD_DIR)/kmain.o: kernel/kmain.c
	$(CC) $(CFLAGS) -c $< -o $@

# Kompilace font8x16.S -> font8x16.o
$(BUILD_DIR)/font8x16.o: kernel/font8x16.S kernel/font8x16.inc
	$(ASM) -f elf64 $< -o $@

# Kompilace fb.c -> fb.o
$(BUILD_DIR)/fb.o: kernel/fb.c kernel/font8x16.inc
	$(CC) $(CFLAGS) -c $< -o $@

# Kompilace string.c -> string.o
$(BUILD_DIR)/string.o: kernel/string.c
	$(CC) $(CFLAGS) -c $< -o $@

# Kompilace keyboard.c -> keyboard.o
$(BUILD_DIR)/keyboard.o: kernel/keyboard.c
	$(CC) $(CFLAGS) -c $< -o $@

# Linkování do ELF
$(KERNEL_ELF): $(BUILD_DIR)/kernel.o $(BUILD_DIR)/kmain.o $(BUILD_DIR)/fb.o $(BUILD_DIR)/keyboard.o $(BUILD_DIR)/font8x16.o $(BUILD_DIR)/string.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD_DIR)/kernel.o $(BUILD_DIR)/kmain.o $(BUILD_DIR)/fb.o $(BUILD_DIR)/keyboard.o $(BUILD_DIR)/font8x16.o $(BUILD_DIR)/string.o

LIMINE_TOOL = ../boot/limine/limine

# Vytvoření ISO s Limine
$(ISO): $(KERNEL_ELF) $(LIMINE_TOOL) ../boot/limine/limine.cfg ../boot/limine/limine-bios.sys ../boot/limine/limine-bios-cd.bin ../boot/limine/limine-uefi-cd.bin
	mkdir -p $(BUILD_DIR)/iso/boot
	mkdir -p $(BUILD_DIR)/iso/boot/limine
	mkdir -p $(BUILD_DIR)/iso/EFI/BOOT
	cp $(KERNEL_ELF) $(BUILD_DIR)/iso/boot/kernel.elf
	cp ../boot/limine/limine.cfg $(BUILD_DIR)/iso/boot/limine.cfg
	cp ../boot/limine/limine.cfg $(BUILD_DIR)/iso/limine.cfg
	cp ../boot/limine/limine.cfg $(BUILD_DIR)/iso/boot/limine/limine.cfg
	cp ../boot/limine/limine-bios.sys $(BUILD_DIR)/iso/           # Root of ISO for BIOS boot
	cp ../boot/limine/limine-bios.sys $(BUILD_DIR)/iso/boot/     # Also in /boot
	cp ../boot/limine/limine-bios.sys $(BUILD_DIR)/iso/boot/limine/
	cp ../boot/limine/limine-bios-cd.bin $(BUILD_DIR)/iso/boot/
	cp ../boot/limine/limine-uefi-cd.bin $(BUILD_DIR)/iso/EFI/BOOT/BOOTX64.EFI

	# BIOS + UEFI bootable ISO
	xorriso -as mkisofs \
		-b boot/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table \
		--efi-boot EFI/BOOT/BOOTX64.EFI \
		-efi-boot-part --efi-boot-image --protective-msdos-label \
		-o $(ISO) $(BUILD_DIR)/iso

	# Instalace Limine do ISO (pro BIOS boot)
	$(LIMINE_TOOL) bios-install $(ISO)

run: $(ISO)
	qemu-system-x86_64 -cdrom $(ISO) -M q35 -m 256M -serial stdio

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run clean