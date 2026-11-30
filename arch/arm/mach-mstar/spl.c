// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2020 Daniel Palmer<daniel@thingy.jp>
 */

#include <debug_uart.h>
#include <hang.h>
#include <init.h>
#include <spl.h>

void board_boot_order(u32 *spl_boot_list)
{
	int index = 0;

	if (IS_ENABLED(CONFIG_SPL_NAND_SUPPORT))
		spl_boot_list[index++] = BOOT_DEVICE_NAND;

	/* The UART is the last resort, for a board with an empty flash */
	if (IS_ENABLED(CONFIG_SPL_YMODEM_SUPPORT))
		spl_boot_list[index++] = BOOT_DEVICE_UART;

	spl_boot_list[index] = BOOT_DEVICE_NONE;
}

void board_init_f(ulong dummy)
{
	if (IS_ENABLED(CONFIG_DEBUG_UART))
		debug_uart_init();

	/* With MSTAR_IPL the vendor IPL has set up the DDR memory */
	if (spl_early_init())
		hang();

	preloader_console_init();
}
