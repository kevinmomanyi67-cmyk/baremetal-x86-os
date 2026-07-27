// Port I/O helper functions
static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ __volatile__ ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ __volatile__ ("outb %0, %1" : : "a"(val), "Nd"(port));
}

// String comparison utility
int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

// VGA Text Mode Constants & Colors
#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80

#define COLOR_BLACK         0x0
#define COLOR_BLUE          0x1
#define COLOR_GREEN         0x2
#define COLOR_CYAN          0x3
#define COLOR_RED           0x4
#define COLOR_LIGHT_GREEN   0xA
#define COLOR_LIGHT_RED     0xC
#define COLOR_WHITE         0xF

static unsigned short *vga_buffer = (unsigned short *)VGA_ADDRESS;
static int cursor_x = 0;
static int cursor_y = 0;

// Global active terminal text color
static unsigned char current_color = COLOR_WHITE;

// Simple PS/2 Keyboard Scan Code to ASCII lookup table
const char scancode_ascii[] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
     0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
     0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
   '*',   0, ' '
};

// Print character with explicit color byte
void putchar_color(char c, unsigned char color) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (color << 8) | ' ';
        }
    } else {
        vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (color << 8) | c;
        cursor_x++;
    }

    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
}

// Default print character using current active color
void putchar(char c) {
    putchar_color(c, current_color);
}

// Print string with explicit color byte
void print_color(const char *str, unsigned char color) {
    for (int i = 0; str[i] != '\0'; i++) {
        putchar_color(str[i], color);
    }
}

// Default print string using current active color
void print(const char *str) {
    print_color(str, current_color);
}

// Clear screen with current background/text attribute
void clear_screen(void) {
    for (int i = 0; i < 80 * 25; i++) {
        vga_buffer[i] = (current_color << 8) | ' ';
    }
    cursor_x = 0;
    cursor_y = 0;
}

// Hardware Reboot via PS/2 Controller
void sys_reboot(void) {
    print_color("\nRebooting system...\n", COLOR_LIGHT_RED);
    
    // Wait for PS/2 buffer to clear
    unsigned char good = 0x02;
    while (good & 0x02) {
        good = inb(0x64);
    }
    // Pulse CPU reset line
    outb(0x64, 0xFE);
}

// Read raw keyboard input
char get_key(void) {
    while (1) {
        if (inb(0x64) & 0x01) { // Check if keyboard controller status has data
            unsigned char scancode = inb(0x60);
            if (!(scancode & 0x80)) { // Key press event (ignore release)
                if (scancode < sizeof(scancode_ascii)) {
                    return scancode_ascii[scancode];
                }
            }
        }
    }
}

void kmain(void) {
    clear_screen();
    print_color("=========================================\n", COLOR_CYAN);
    print_color("       Welcome to Bare-Metal OS!         \n", COLOR_LIGHT_GREEN);
    print_color("=========================================\n\n", COLOR_CYAN);
    print("Commands: 'hello', 'clear', 'about', 'green', 'red', 'white', 'reboot'\n\n");
    print("OS> ");

    char buffer[128];
    int buf_idx = 0;

    while (1) {
        char key = get_key();

        if (key == '\n') {
            buffer[buf_idx] = '\0';
            print("\n");

            // Basic Shell Commands
            if (buf_idx > 0) {
                if (strcmp(buffer, "hello") == 0) {
                    print_color("Hello from custom kernel logic!\n", COLOR_LIGHT_GREEN);
                } else if (strcmp(buffer, "clear") == 0) {
                    clear_screen();
                } else if (strcmp(buffer, "about") == 0) {
                    print_color("OS Version: 1.1.0 (Color Enabled)\n", COLOR_CYAN);
                } else if (strcmp(buffer, "green") == 0) {
                    current_color = COLOR_LIGHT_GREEN;
                    print("Text color changed to green.\n");
                } else if (strcmp(buffer, "red") == 0) {
                    current_color = COLOR_LIGHT_RED;
                    print("Text color changed to red.\n");
                } else if (strcmp(buffer, "white") == 0) {
                    current_color = COLOR_WHITE;
                    print("Text color changed to white.\n");
                } else if (strcmp(buffer, "reboot") == 0) {
                    sys_reboot();
                } else {
                    print_color("Unknown command: ", COLOR_LIGHT_RED);
                    print(buffer);
                    print("\n");
                }
            }

            buf_idx = 0;
            print("OS> ");
        } else if (key == '\b') {
            if (buf_idx > 0) {
                buf_idx--;
                putchar('\b');
            }
        } else if (key != 0) {
            if (buf_idx < 127) {
                buffer[buf_idx++] = key;
                putchar(key);
            }
        }
    }
}