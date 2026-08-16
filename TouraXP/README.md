# TouraXP Operating System

A Windows XP-styled operating system built from scratch.

## Features

- **XP-style Boot Screen**: Classic blue background with progress bar
- **32-bit Protected Mode**: Full access to memory above 1MB
- **Multiboot Compatible**: Works with GRUB bootloader
- **VGA Text Output**: Direct video memory access

## Current Capabilities

✅ Boots via GRUB (Multiboot standard)  
✅ Displays XP-style boot screen  
✅ Runs in 32-bit protected mode  
✅ Basic text output to screen  

## Future Roadmap

- [ ] Memory Management (Paging)
- [ ] Filesystem Support (FAT32/EXT2)
- [ ] Multitasking/Scheduling
- [ ] Device Drivers (Keyboard, Mouse, Disk)
- [ ] GUI Implementation
- [ ] System Calls API

## Building

### Prerequisites

```bash
# Install cross-compiler (example for Ubuntu/Debian)
sudo apt-get install gcc-multilib nasm qemu-system-x86 grub-pc-bin xorriso
```

### Build Commands

```bash
make all
```

### Run in QEMU

```bash
make run
```

## Project Structure

```
TouraXP/
├── boot/          # Bootloader assembly code
├── src/           # Kernel C source code
├── include/       # Header files
├── grub/          # GRUB configuration
├── Makefile       # Build system
└── README.md      # This file
```

## License

MIT License - Feel free to use and modify.
