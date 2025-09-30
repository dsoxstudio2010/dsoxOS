// Multiboot header
#define MULTIBOOT_HEADER_MAGIC 0x1BADB002
#define MULTIBOOT_HEADER_FLAGS 0x00000003

__attribute__((section(".multiboot")))
const unsigned int multiboot_header[] = {
    MULTIBOOT_HEADER_MAGIC,
    MULTIBOOT_HEADER_FLAGS,
    -(MULTIBOOT_HEADER_MAGIC + MULTIBOOT_HEADER_FLAGS)
};

// ==================== ФУНКЦИИ ДЛЯ РАБОТЫ С ПОРТАМИ ====================

// Чтение байта из порта
static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    asm volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

// Запись байта в порт
static inline void outb(unsigned short port, unsigned char data) {
    asm volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

// ==================== system output (VGA) ====================

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

// func pos cursor
struct terminal {
    int cursor_x;
    int cursor_y;
    unsigned char color;
    volatile char* buffer;
    int cursor_visible;
    int cursor_counter;
};

struct terminal term;

// ==================== func ====================

void terminal_putchar(char c);
void terminal_putentryat(char c, unsigned char color, int x, int y);
void terminal_scroll();
void update_cursor_display();
void move_cursor(int x, int y);

// ==================== cursor ====================

// update cursor
void update_cursor_display() {
    int index = term.cursor_y * VGA_WIDTH + term.cursor_x;
    
    if (term.cursor_visible && term.cursor_x < VGA_WIDTH) {
        // lyking cursor (inversia color)
        unsigned char current_color = term.buffer[index * 2 + 1];
        unsigned char inverted_color = ((current_color >> 4) & 0x0F) | ((current_color & 0x0F) << 4);
        term.buffer[index * 2 + 1] = inverted_color;
    } else {
        // back normal color
        term.buffer[index * 2 + 1] = term.color;
    }
}

// go go go cursor
void move_cursor(int x, int y) {
    // reset pos
    update_cursor_display();
    
    // new pos
    term.cursor_x = x;
    term.cursor_y = y;
    
    // update
    update_cursor_display();
}

// ==================== ТАЙМЕР ДЛЯ МИГАНИЯ КУРСОРА ====================

// Счетчик для мигания курсора
volatile int timer_ticks = 0;

// Простая эмуляция таймера
void timer_handler() {
    timer_ticks++;
    
    // Мигаем курсором
    if (timer_ticks % 2000000 == 0) { //cursor ticks
        term.cursor_visible = !term.cursor_visible;
        update_cursor_display();
    }
}

// ==================== ЭКСПОРТИРУЕМЫЕ ФУНКЦИИ ====================

// Эти функции будут доступны приложениям
void print(const char* str) {
    // Скрываем курсор на время вывода
    int old_cursor_state = term.cursor_visible;
    term.cursor_visible = 0;
    update_cursor_display();
    
    while (*str) {
        terminal_putchar(*str++);
    }
    
    // Восстанавливаем состояние курсора
    term.cursor_visible = old_cursor_state;
    update_cursor_display();
}

void terminal_setcolor(unsigned char color) {
    term.color = color;
}

unsigned char make_color(unsigned char fg, unsigned char bg) {
    return fg | bg << 4;
}

void terminal_initialize() {
    term.cursor_x = 0;
    term.cursor_y = 0;
    term.color = make_color(7, 0); // fack my ass
    term.buffer = (volatile char*)VGA_MEMORY;
    term.cursor_visible = 1;
    term.cursor_counter = 0;
    
    // clear display
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            const int index = y * VGA_WIDTH + x;
            term.buffer[index * 2] = ' ';
            term.buffer[index * 2 + 1] = term.color;
        }
    }
    
    // init cursor
    update_cursor_display();
}

// ==================== term func ====================
// go go go cursor
void terminal_putentryat(char c, unsigned char color, int x, int y) {
    const int index = y * VGA_WIDTH + x;
    term.buffer[index * 2] = c;
    term.buffer[index * 2 + 1] = color;
}

// display huina
void terminal_scroll() {
    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            const int src_index = y * VGA_WIDTH + x;
            const int dst_index = (y - 1) * VGA_WIDTH + x;
            term.buffer[dst_index * 2] = term.buffer[src_index * 2];
            term.buffer[dst_index * 2 + 1] = term.buffer[src_index * 2 + 1];
        }
    }
    
    for (int x = 0; x < VGA_WIDTH; x++) {
        const int index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
        term.buffer[index * 2] = ' ';
        term.buffer[index * 2 + 1] = term.color;
    }
    
    term.cursor_y = VGA_HEIGHT - 1;
}

// input huini
void terminal_putchar(char c) {
    // fack cursor input
    int old_cursor_state = term.cursor_visible;
    term.cursor_visible = 0;
    update_cursor_display();
    
    if (c == '\n') {
        term.cursor_x = 0;
        term.cursor_y++;
    } else if (c == '\r') {
        term.cursor_x = 0;
    } else if (c == '\t') {
        term.cursor_x = (term.cursor_x + 8) & ~7;
    } else if (c == '\b') {
        if (term.cursor_x > 0) {
            term.cursor_x--;
            terminal_putentryat(' ', term.color, term.cursor_x, term.cursor_y);
        }
    } else {
        terminal_putentryat(c, term.color, term.cursor_x, term.cursor_y);
        term.cursor_x++;
    }
    
    if (term.cursor_x >= VGA_WIDTH) {
        term.cursor_x = 0;
        term.cursor_y++;
    }
    
    if (term.cursor_y >= VGA_HEIGHT) {
        terminal_scroll();
    }
    
    // sykaa update cursor
    term.cursor_visible = old_cursor_state;
    update_cursor_display();
}

// ==================== СИСТЕМА ВВОДА (КЛАВИАТУРА) ====================

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

// Scancodes клавиш
unsigned char keyboard_map[128] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

// Ожидание ввода с клавиатуры
char keyboard_read() {
    unsigned char status;
    char keycode;
    
    do {
        status = inb(KEYBOARD_STATUS_PORT);
        
        // Обновляем мигание курсора пока ждем ввод
        timer_ticks++;
        if (timer_ticks % 2000000 == 0) { //cursor ticks
            term.cursor_visible = !term.cursor_visible;
            update_cursor_display();
        }
        
    } while (!(status & 0x01));
    
    keycode = inb(KEYBOARD_DATA_PORT);
    
    if (keycode & 0x80) {
        return 0;
    }
    
    return keyboard_map[keycode];
}

// ==================== utils ====================

// fack
int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

// this sis long pipin 
int strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

// ==================== sys apps ====================

// apps
extern void neofetch();
extern void about();
extern void help();

// clear display
void clear_screen() {
    terminal_initialize();
}

// facka command
void execute_command(const char* command) {
    if (strcmp(command, "neofetch") == 0) {
        neofetch();
    } else if (strcmp(command, "about") == 0) {
        about();
    } else if (strcmp(command, "help") == 0) {
        help();
    } else if (strcmp(command, "clear") == 0) {
        clear_screen();
    } else if (strlen(command) > 0) {
        print("Unknown command: '");
        print(command);
        print("'\nType 'help' for available commands.\n");
    }
}
// ==================== base funck ====================

void kernel_main(void) {
    terminal_initialize();
    
    // init timer
    timer_ticks = 0;
    
    print("=== DsoxOS App System ===\n");
    print("Type 'help' for available commands\n\n");
    print(">$ ");
    
    char input_buffer[256];
    int buffer_pos = 0;
    
    while (1) {
        char key = keyboard_read();
        if (key) {
            if (key == '\n') {
                input_buffer[buffer_pos] = '\0';
                print("\n");
                execute_command(input_buffer);
                buffer_pos = 0;
                print("\n>$ ");
            } else if (key == '\b') {
                if (buffer_pos > 0) {
                    buffer_pos--;
                    terminal_putchar('\b');
                    terminal_putchar(' ');
                    terminal_putchar('\b');
                }
            } else {
                if (buffer_pos < 255 && key >= 32 && key <= 126) {
                    input_buffer[buffer_pos++] = key;
                    terminal_putchar(key);
                }
            }
        }
        
        //bluaaaat update cursor
        timer_handler();
    }
}
