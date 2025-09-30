#ifndef SYSTEM_H
#define SYSTEM_H


void print(const char* str);
void terminal_setcolor(unsigned char color);
unsigned char make_color(unsigned char fg, unsigned char bg);
void terminal_initialize();

#endif
