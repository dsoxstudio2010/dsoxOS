//kernel func
extern void print(const char* str);
extern void terminal_setcolor(unsigned char color);
extern unsigned char make_color(unsigned char fg, unsigned char bg);

void about() {
    terminal_setcolor(make_color(11, 0)); // gay(goluboi)
    print("=== DsoxOS Information ===\n\n");
    
    terminal_setcolor(make_color(2, 0)); // green
    print("Version: 0.1.0\n");
    print("Build: 2025.09.30\n");
    print("Developer: dsox\n");
    print("Features: VGA, Keyboard, Apps\n");
    
    terminal_setcolor(make_color(7, 0)); // light
}

void help() {
    terminal_setcolor(make_color(14, 0)); // yellow
    print("=== Available Commands ===\n\n");
    
    terminal_setcolor(make_color(2, 0));
    print("neofetch");
    terminal_setcolor(make_color(7, 0));
    print(" - Show system info\n");
    
    terminal_setcolor(make_color(2, 0));
    print("about   ");
    terminal_setcolor(make_color(7, 0));
    print(" - About DsoxOS\n");
    
    terminal_setcolor(make_color(2, 0));
    print("help    ");
    terminal_setcolor(make_color(7, 0));
    print(" - Show this help\n");
    
    terminal_setcolor(make_color(2, 0));
    print("clear   ");
    terminal_setcolor(make_color(7, 0));
    print(" - Clear screen\n");
    
    terminal_setcolor(make_color(7, 0));
}
