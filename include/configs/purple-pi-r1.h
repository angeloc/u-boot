/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Industio Purple Pi R1
 *
 * Copyright (c) 2026 Angelo Compagnucci <angelo.compagnucci@gmail.com>
 */

#ifndef __PURPLE_PI_R1_CONFIG_H
#define __PURPLE_PI_R1_CONFIG_H

#define CFG_SYS_SDRAM_BASE		0x20000000

/* The ARM generic timer, CNTFRQ is not set by the previous stages */
#define CFG_SYS_HZ_CLOCK		6000000

#endif /* __PURPLE_PI_R1_CONFIG_H */
