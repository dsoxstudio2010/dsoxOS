#ifndef IO_H
#define IO_H

// бляяяяяяя я блять заебался
static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    asm volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

// Запись байта в порт порнуха какаято
static inline void outb(unsigned short port, unsigned char data) {
    asm volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

// я заебался
static inline unsigned short inw(unsigned short port) {
    unsigned short result;
    asm volatile("inw %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

// хуйня для записи в ёбаный порт сукааааа работай твар
static inline void outw(unsigned short port, unsigned short data) {
    asm volatile("outw %0, %1" : : "a"(data), "Nd"(port));
}

#endif
