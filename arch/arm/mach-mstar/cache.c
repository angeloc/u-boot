// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2020 Daniel Palmer<daniel@thingy.jp>
 */

#include <asm/armv7.h>
#include <asm/io.h>
#include <asm/arch/mstarv7.h>

/*
 * The memory interface unit (MIU) buffers writes to the DDR memory.
 * The data must be out of this pipe before a device does DMA.
 */
static void mstar_miu_flush(void)
{
	/* toggle the flush miu pipe fire bit */
	writew_relaxed(0, L3BRIDGE + L3BRIDGE_FLUSH);
	barrier();
	writew_relaxed(L3BRIDGE_FLUSH_TRIGGER, L3BRIDGE + L3BRIDGE_FLUSH);
	barrier();

	/* wait for flush to complete */
	while (!(readw_relaxed(L3BRIDGE + L3BRIDGE_STATUS) &
		 L3BRIDGE_STATUS_DONE))
		;
}

void v7_outer_cache_flush_all(void)
{
	barrier();
	mstar_miu_flush();
}

void v7_outer_cache_flush_range(u32 start, u32 end)
{
	barrier();
	mstar_miu_flush();
}

void v7_outer_cache_inval_all(void)
{
	barrier();
	mstar_miu_flush();
}

void v7_outer_cache_inval_range(u32 start, u32 end)
{
	barrier();
	mstar_miu_flush();
}
