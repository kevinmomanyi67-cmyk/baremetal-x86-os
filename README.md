Bare-Metal x86 Operating System (my_os)
A minimal, bare-metal 32-bit Operating System written from scratch in x86 Assembly (NASM) and freestanding C, built to run directly on x86 hardware or via virtualized emulators like QEMU.

🛠 Project Architecture & Components
Plaintext
my_os/
├── boot.asm          # Multiboot header & 32-bit Protected Mode entry point
├── kernel.c          # VGA text driver, PS/2 keyboard driver, & shell logic
├── linker.ld         # Memory layout configuration for the executable
├── Makefile          # Compilation and ISO generation script
└── .vscode/          # VS Code IntelliSense configurations
1. Bootloader (boot.asm)
Complies with the Multiboot Specification, making it loadable by GRUB or QEMU directly.

Disables CPU interrupts (cli) and hands control over to kmain() in kernel.c.

Contains an infinite halt loop (hlt / jmp .halt) in case the kernel returns.

2. Kernel & Drivers (kernel.c)
VGA Text Driver: Writes directly to physical memory address 0xB8000 to render ASCII characters and 4-bit foreground/background colors.

PS/2 Keyboard Driver: Polls status port 0x64 and reads physical key scancodes directly from data port 0x60.

Hardware Power Control: Communicates with the PS/2 controller at port 0x64 to trigger an immediate hardware CPU reboot.

Interactive Shell: Implements string handling (strcmp), input buffering, cursor management, and basic system execution.

3. Memory Linker (linker.ld)
Loads the kernel binary starting at physical address 1MB (0x100000) to avoid reserved BIOS memory regions.

Shell Command Reference
hello - Displays custom kernel greeting in light green text.

about - Prints system kernel build details.

green - Sets active system font color to light green.

red - Sets active system font color to light red.

white - Resets active system font color to white.

clear - Clears the display screen buffer and resets cursor position.

reboot - Triggers CPU reset pulse via port 0x64.
