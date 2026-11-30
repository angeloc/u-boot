/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Registers of the MStar/SigmaStar ARMv7 SoCs
 *
 * Copyright (c) 2020 Daniel Palmer <daniel@thingy.jp>
 */

#ifndef __ASM_ARCH_MSTARV7_H
#define __ASM_ARCH_MSTARV7_H

#include <linux/bitops.h>

#define MSTAR_SRAM			0xa0000000
#define MSTAR_DRAM			0x20000000

#define GICC				0x16002000
#define GICC_CTLR			0x0

#define PMSLEEP				0x1f001c00
#define PMSLEEP_RESET			0xb8
#define PMSLEEP_RESET_ARM		0xff
#define PMSLEEP_RESET_FIRE		0x79

#define CHIPID				0x1f003c00
#define CHIPID_SSD20XD			0xf0

#define DID				0x1f007000

#define L3BRIDGE			0x1f204400
#define L3BRIDGE_FLUSH			0x14
#define L3BRIDGE_FLUSH_TRIGGER		BIT(0)
#define L3BRIDGE_STATUS			0x40
#define L3BRIDGE_STATUS_DONE		BIT(12)

#define CLKGEN				0x1f207000
#define CLKGEN_EMAC_AHB			0x108

#define SCCLKGEN			0x1f226600
#define SCCLKGEN_EMAC_RX		0x88
#define SCCLKGEN_EMAC_TX		0x8c

#endif /* __ASM_ARCH_MSTARV7_H */
