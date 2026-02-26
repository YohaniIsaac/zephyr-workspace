/*
 * Copyright (c) 2025 Zephyr Home Automation Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("=================================\n");
    printk("Sistema Domótico - Nodo Principal\n");
    printk("Fase 0: QEMU Validation\n");
    printk("=================================\n");
    printk("Board: %s\n", CONFIG_BOARD);
    printk("\n");
    printk("Hello World! Sistema inicializado correctamente.\n");
    printk("\n");

    return 0;
}
