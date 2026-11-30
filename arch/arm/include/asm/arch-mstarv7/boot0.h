/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Second stage (after bootrom) and Third stage (After IPL)
 * header for MStar/SigmaStar Arm v7 SoCs.
 *
 * Copyright (c) 2020 Daniel Palmer <daniel@thingy.jp>.
 */

#if defined(CONFIG_XPL_BUILD)
/* The first 4 bytes should be an instruction */
	b __ipl_init

	/*
	 * This is needed for the boot ROM or the IPL to jump into our
	 * image.
	 */
0:
	.ascii	CONFIG_MSTAR_IPL_MAGIC
1:
	.if (1b - 0b) != 4
	.error "CONFIG_MSTAR_IPL_MAGIC must be 4 characters long"
	.endif

	/*
	 * The rest of the header is filled in by fix_ipl_hdr.py
	 */

	/* this is the size of the image to load */
	.2byte	0x0000

	/* this seems to be the chip id */
	.byte	0x0

	/* this is something to do with authentication */
	.byte	0x0

	/* this is a checksum, doesn't always need to be right */
	.long	0x0000

__ipl_init:
	b	reset
#endif

_start:
	ARM_VECTORS
