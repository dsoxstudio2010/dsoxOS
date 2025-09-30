#!/bin/bash

# Запуск ОС в QEMU
echo "Запуск DsoxOS в QEMU..."
qemu-system-x86_64 -cdrom build/dsoxos.iso
