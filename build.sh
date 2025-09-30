#!/bin/bash

echo "=== Компиляция DsoxOS с отдельными приложениями ==="

# Очистка
rm -rf build
rm -rf isodir

# Создаем директории
mkdir -p build
mkdir -p isodir/boot/grub

echo "Компиляция boot.s..."
nasm -f elf32 kernel/boot.s -o build/boot.o

echo "Компиляция kernel.c..."
gcc -std=gnu99 -ffreestanding -O2 -m32 -c kernel/kernel.c -o build/kernel.o

echo "Компиляция приложений..."
gcc -std=gnu99 -ffreestanding -O2 -m32 -c apps/neofetch.c -o build/neofetch.o
gcc -std=gnu99 -ffreestanding -O2 -m32 -c apps/other_apps.c -o build/other_apps.o

echo "Линковка..."
ld -m elf_i386 -T kernel/linker.ld -o build/myos.kernel build/boot.o build/kernel.o build/neofetch.o build/other_apps.o

# Проверяем что ядро создано
if [ ! -f "build/myos.kernel" ]; then
    echo "ОШИБКА: Файл ядра не создан!"
    exit 1
fi

echo "Создание ISO..."
cp build/myos.kernel isodir/boot/
cp cfg/grub.cfg isodir/boot/grub/
grub-mkrescue -o build/dsoxos.iso isodir

echo "=== Готово! ==="
echo "Запуск: ./run.sh"
