# TouraXP Makefile

CC = gcc
LD = ld
NASM = nasm
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -I./include
LDFLAGS = -m elf_i386 -Ttext 0x100000 --oformat binary

# Source files
BOOT_ASM = boot/boot.asm
KERNEL_C = src/kernel.c src/screen.c
KERNEL_ASM_OBJ = boot/boot.o
KERNEL_C_OBJ = kernel.o

# Output
KERNEL_BIN = kernel.bin
ISO = touraxp.iso

all: $(KERNEL_BIN)

$(KERNEL_BIN): $(KERNEL_ASM_OBJ) $(KERNEL_C_OBJ)
$(LD) $(LDFLAGS) -o $@ $^

boot/boot.o: $(BOOT_ASM)
$(NASM) -f elf32 -o $@ $<

kernel.o: $(KERNEL_C)
$(CC) $(CFLAGS) -c -o $@ src/kernel.c src/screen.c

# Create bootable ISO
iso: $(KERNEL_BIN)
mkdir -p isodir/boot/grub
cp $(KERNEL_BIN) isodir/boot/kernel.bin
cp grub/grub.cfg isodir/boot/grub/
grub-mkrescue -o $(ISO) isodir

# Run in QEMU
run: $(KERNEL_BIN)
qemu-system-i386 -kernel $(KERNEL_BIN)

# Run with ISO
run-iso: iso
qemu-system-i386 -cdrom $(ISO)

clean:
rm -f *.o boot/*.o $(KERNEL_BIN) $(ISO)
rm -rf isodir

.PHONY: all clean run run-iso iso
