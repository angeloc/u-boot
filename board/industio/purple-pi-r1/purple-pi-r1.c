// SPDX-License-Identifier: GPL-2.0+
/*
 * Industio Purple Pi R1
 *
 * Copyright (c) 2026 Angelo Compagnucci <angelo.compagnucci@gmail.com>
 */

#include <fdt_support.h>
#include <init.h>
#include <stdio.h>

int board_init(void)
{
	return 0;
}

int ft_board_setup(void *blob, struct bd_info *bd)
{
	int ret;

	/*
	 * The flash layout is in the U-Boot device tree only. A kernel
	 * device tree without the flash node is not a reason to stop.
	 */
	ret = fdt_copy_fixed_partitions(blob);
	if (ret)
		printf("No flash partitions for the OS: %d\n", ret);

	return 0;
}
