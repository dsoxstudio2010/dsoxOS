//херня полная
extern void print(const char* str);
extern void terminal_setcolor(unsigned char color);
extern unsigned char make_color(unsigned char fg, unsigned char bg);

void neofetch() {
    // ASCII DsoxOS
    terminal_setcolor(make_color(4, 0)); // Красный
    print("    ____     \n"); //почемуто отоброжается не правильно
    print("   / _  \ ____  _____  __ \n");
    print("  / / / // __/ / _ \ \/ / \n"); 
    print(" / /_/ / \__ \/ // />//<  \n");
    print("/_____/ /____/\___//_/\_\ \n"); 
    print("   ___   ____    \n");
    print("  / _ \ / __/    \n");
    print(" / // / \__ \    \n");
    print(" \___/ /____/    \n");
    

    /* арт от дип сика
    print("    __     _  _  __\n");
    print("   /  \\/  \\ / _ \\| |/ /\n");
    print("  / / / / / / // / \\ /   / \n");
    print(" / /_/ / /_/ // /_/ /   |  \n");
    print("/_/\\__/ \\__/_/|_|  \n");
    print("      _   __\n");
    print("     / _ \\ / __/\n");
    print("    / // // _/  \n");
    print("   /__//_/  \n\n");
    */
    // system info
    terminal_setcolor(make_color(2, 0)); // green
    print("OS: ");
    terminal_setcolor(make_color(7, 0)); // light
    print("DsoxOS\n");
    
    terminal_setcolor(make_color(2, 0));
    print("Kernel: ");
    terminal_setcolor(make_color(7, 0));
    print("0.1.0\n");
    
    terminal_setcolor(make_color(2, 0));
    print("Arch: ");
    terminal_setcolor(make_color(7, 0));
    print("x86\n");
    
    terminal_setcolor(make_color(2, 0));
    print("Developer: ");
    terminal_setcolor(make_color(7, 0));
    print("dsox\n");
    
    // back normal color
    terminal_setcolor(make_color(7, 0));
}
