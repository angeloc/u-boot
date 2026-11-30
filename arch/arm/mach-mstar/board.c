// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2020 Daniel Palmer<daniel@thingy.jp>
 */

#include <env.h>
#include <init.h>
#include <net.h>
#include <asm/io.h>
#include <asm/arch/mstarv7.h>
#include <linux/bitops.h>
#include <u-boot/crc.h>

#define GICC_CTLR_FIQ_BYP_DIS_GRP0	BIT(5)
#define GICC_CTLR_IRQ_BYP_DIS_GRP0	BIT(6)
#define GICC_CTLR_FIQ_BYP_DIS_GRP1	BIT(7)
#define GICC_CTLR_IRQ_BYP_DIS_GRP1	BIT(8)

/*
 * There is no clock driver yet. Ungate the three clocks of the EMAC and
 * select the first parent of each: the AHB clock in the main clock
 * generator, the receive and the transmit clocks in the "sc_gp_ctrl"
 * block.
 */
static void mstar_emac_clk_enable(void)
{
	writeb(0, CLKGEN + CLKGEN_EMAC_AHB);
	writeb(0, SCCLKGEN + SCCLKGEN_EMAC_RX);
	writeb(0, SCCLKGEN + SCCLKGEN_EMAC_TX);
}

/*
 * The SoC has no MAC address of its own. Make a stable, locally
 * administered one from the unique device ID.
 */
static void mstar_set_ethaddr(void)
{
	u8 did[6], mac_addr[6];
	u32 didcrc32;
	int i;

	if (env_get("ethaddr"))
		return;

	/* The device ID is in three 16 bit registers */
	for (i = 0; i < 3; i++) {
		u16 val = readw(DID + i * 4);

		did[i * 2] = val & 0xff;
		did[i * 2 + 1] = val >> 8;
	}

	didcrc32 = crc32(0, did, sizeof(did));

	mac_addr[0] = 0xbe;
	mac_addr[1] = 0xe0 | ((didcrc32 >> 28) & 0xf);
	mac_addr[2] = (didcrc32 >> 20) & 0xff;
	mac_addr[3] = (didcrc32 >> 12) & 0xff;
	mac_addr[4] = (didcrc32 >> 4) & 0xff;
	mac_addr[5] = (didcrc32 << 4) & 0xf0;

	eth_env_set_enetaddr("ethaddr", mac_addr);
}

int arch_misc_init(void)
{
	/*
	 * This is needed to stop FIQ interrupts bypassing the GIC.
	 * The vendor code has this in the irqchip driver of its kernel,
	 * the mainline kernel expects the boot loader to have done it.
	 */
	writel(GICC_CTLR_FIQ_BYP_DIS_GRP0 | GICC_CTLR_IRQ_BYP_DIS_GRP0 |
	       GICC_CTLR_FIQ_BYP_DIS_GRP1 | GICC_CTLR_IRQ_BYP_DIS_GRP1,
	       GICC + GICC_CTLR);

	if (IS_ENABLED(CONFIG_MACB)) {
		mstar_emac_clk_enable();
		mstar_set_ethaddr();
	}

	return 0;
}
