// SPDX-License-Identifier: GPL-2.0+
/*
 * MStar/SigmaStar integrated Ethernet PHY
 *
 * The PHY has no ID registers, it is bound through its
 * "ethernet-phy-idDEAD.B33F" compatible string. Its analog part must be
 * powered up through the "phyana" registers before it does anything.
 *
 * Copyright (c) 2020 Daniel Palmer <daniel@thingy.jp>
 */

#include <phy.h>
#include <asm/io.h>
#include <dm/ofnode.h>
#include <linux/bitops.h>
#include <linux/delay.h>

#define MSC313E_PHY_ID		0xdeadb33f

/*
 * The analog registers: three banks, the registers are 16 bits wide and
 * there is one every 4 bytes.
 */
/* Bank 1 */
#define BANK1			0x200
#define REG_ANARST		(BANK1 + 0x8)
#define ANARST			BIT(5)
#define REG_ADCCLKSEL		(BANK1 + 0x74)
#define ADCCLKSEL		BIT(8)
#define REG_REF			(BANK1 + 0x174)
#define REFPD			GENMASK(15, 14)
#define REG_ADCPL		(BANK1 + 0x198)
#define ADCPLPD			BIT(4)
#define REG_LDO			(BANK1 + 0x1f8)
/* Bank 2 */
#define BANK2			0x400
#define REG_200GAT		(BANK2 + 0x60)
#define TWOHUNDREDGAT		BIT(4)
#define REG_TX1			(BANK2 + 0x74)
#define TXPD1			GENMASK(7, 0)
#define REG_CLKOADCSEL		(BANK2 + 0x114)
#define CLKOADCSEL		GENMASK(7, 0)
#define REG_SADC		(BANK2 + 0x140)
#define SADCPD			GENMASK(13, 12)
#define REG_100GAT		(BANK2 + 0x188)
#define HUNDREDGAT		BIT(14)
#define REG_TX2			(BANK2 + 0x1e0)
#define TXPD2			GENMASK(15, 8)

static void msc313e_powerup(void __iomem *phyana)
{
	setbits_le16(phyana + REG_ANARST, ANARST);
	mdelay(100);
	clrbits_le16(phyana + REG_ANARST, ANARST);
	mdelay(100);

	/* "Power-on LDO" */
	writew(0, phyana + REG_LDO);
	/* "Power-on SADC" */
	clrbits_le16(phyana + REG_SADC, SADCPD);
	/* "Power-on ADCPL" */
	clrbits_le16(phyana + REG_ADCPL, ADCPLPD);
	/* "Power-on REF" */
	clrbits_le16(phyana + REG_REF, REFPD);
	/* "Power-on TX" */
	clrbits_le16(phyana + REG_TX1, TXPD1);
	/* "Power-on TX" */
	clrbits_le16(phyana + REG_TX2, TXPD2);
	/* "CLKO_ADC_SEL" */
	clrsetbits_le16(phyana + REG_CLKOADCSEL, CLKOADCSEL, 1);
	/* "reg_adc_clk_select" */
	setbits_le16(phyana + REG_ADCCLKSEL, ADCCLKSEL);
	/* "100gat" */
	clrbits_le16(phyana + REG_100GAT, HUNDREDGAT);
	/* "200gat" */
	clrbits_le16(phyana + REG_200GAT, TWOHUNDREDGAT);
}

static int mstar_phy_config(struct phy_device *phydev)
{
	struct ofnode_phandle_args args;
	fdt_addr_t phyana;
	ofnode node;
	int ret;

	node = phy_get_ofnode(phydev);
	if (!ofnode_valid(node))
		return -EINVAL;

	ret = ofnode_parse_phandle_with_args(node, "mstar,phyana", NULL, 0, 0,
					     &args);
	if (ret)
		return ret;

	phyana = ofnode_get_addr(args.node);
	if (phyana == FDT_ADDR_T_NONE)
		return -EINVAL;

	msc313e_powerup((void __iomem *)phyana);

	genphy_config_aneg(phydev);
	genphy_restart_aneg(phydev);

	return 0;
}

U_BOOT_PHY_DRIVER(msc313e) = {
	.name		= "MStar/SigmaStar MSC313e ethernet PHY",
	.uid		= MSC313E_PHY_ID,
	.mask		= 0xffffffff,
	.features	= PHY_BASIC_FEATURES,
	.config		= mstar_phy_config,
	.startup	= genphy_startup,
	.shutdown	= genphy_shutdown,
};
