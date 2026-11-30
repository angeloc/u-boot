// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2020 Daniel Palmer<daniel@thingy.jp>
 */

#include <cpu_func.h>
#include <stdio.h>
#include <asm/io.h>
#include <asm/arch/mstarv7.h>

void enable_caches(void)
{
	icache_enable();
	dcache_enable();
}

void reset_cpu(void)
{
	writew(PMSLEEP_RESET_ARM, PMSLEEP + PMSLEEP_RESET);
	writew(PMSLEEP_RESET_FIRE, PMSLEEP + PMSLEEP_RESET);

	while (true)
		;
}

int print_cpuinfo(void)
{
	u8 chipid = readb(CHIPID);

	printf("SoC:   MStar/SigmaStar %s (chip ID 0x%02x)\n",
	       chipid == CHIPID_SSD20XD ? "SSD20xD" : "ARMv7", chipid);

	return 0;
}
