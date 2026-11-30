// SPDX-License-Identifier: GPL-2.0
/*
 * MStar/SigmaStar MSC313 ISP controller
 *
 * This is the controller of the SPI flash the SoC boots from, a SPI NOR
 * or a SPI NAND. Only the byte at a time "manual" mode is used here.
 *
 * Copyright (c) 2020 Daniel Palmer <daniel@thingy.jp>
 */

#include <dm.h>
#include <spi.h>
#include <asm/io.h>
#include <linux/bitops.h>
#include <linux/delay.h>
#include <linux/errno.h>

#define REG_PASSWORD			0x0
#define VAL_PASSWORD_UNLOCK		0xAAAA
#define VAL_PASSWORD_LOCK		0x5555
#define REG_SPI_WDATA			0x10
#define REG_SPI_RDATA			0x14
#define REG_SPI_CLKDIV			0x18
#define VAL_SPI_CLKDIV_8		0x40
#define REG_SPI_CECLR			0x20
#define BIT_SPI_CECLR_CLEAR		BIT(0)
#define REG_SPI_RDREQ			0x30
#define BIT_SPI_RDREQ_REQ		BIT(0)
#define REG_SPI_RD_DATARDY		0x54
#define BIT_SPI_RD_DATARDY_READY	BIT(0)
#define REG_SPI_WR_DATARDY		0x58
#define BIT_SPI_WR_DATARDY_READY	BIT(0)
#define REG_TRIGGER_MODE		0xa8
#define VAL_TRIGGER_MODE_ENABLE		0x3333
#define VAL_TRIGGER_MODE_DISABLE	0x2222

/* A byte takes less than a microsecond, this is far more than enough */
#define MSC313_ISP_READY_LOOPS		1000000

struct msc313_isp_priv {
	void __iomem *regs;
};

static int msc313_isp_wait_ready(void __iomem *reg, u8 ready)
{
	unsigned int loops = MSC313_ISP_READY_LOOPS;

	while (!(readb(reg) & ready)) {
		if (!--loops)
			return -ETIMEDOUT;
	}

	return 0;
}

static void msc313_isp_transaction_start(struct msc313_isp_priv *priv)
{
	writew(VAL_PASSWORD_UNLOCK, priv->regs + REG_PASSWORD);
	writew(VAL_TRIGGER_MODE_ENABLE, priv->regs + REG_TRIGGER_MODE);
}

static int msc313_isp_writebyte(struct msc313_isp_priv *priv, u8 value)
{
	writeb(value, priv->regs + REG_SPI_WDATA);

	return msc313_isp_wait_ready(priv->regs + REG_SPI_WR_DATARDY,
				     BIT_SPI_WR_DATARDY_READY);
}

static int msc313_isp_readbyte(struct msc313_isp_priv *priv, u8 *dest)
{
	int ret;

	writeb(BIT_SPI_RDREQ_REQ, priv->regs + REG_SPI_RDREQ);

	ret = msc313_isp_wait_ready(priv->regs + REG_SPI_RD_DATARDY,
				    BIT_SPI_RD_DATARDY_READY);
	if (ret)
		return ret;

	*dest = readb(priv->regs + REG_SPI_RDATA);

	return 0;
}

static void msc313_isp_transaction_end(struct msc313_isp_priv *priv)
{
	writeb(BIT_SPI_CECLR_CLEAR, priv->regs + REG_SPI_CECLR);
	/* Make sure the slave actually sees the CS edge */
	udelay(5);
	writew(VAL_TRIGGER_MODE_DISABLE, priv->regs + REG_TRIGGER_MODE);
	writew(VAL_PASSWORD_LOCK, priv->regs + REG_PASSWORD);
}

static int msc313_isp_xfer(struct udevice *dev, unsigned int bitlen,
			   const void *dout, void *din, unsigned long flags)
{
	struct msc313_isp_priv *priv = dev_get_priv(dev->parent);
	unsigned int bytes = bitlen / 8;
	const u8 *txd = dout;
	u8 *rxd = din;
	unsigned int i;
	int ret = 0;

	if (bitlen % 8)
		return -EINVAL;

	if (flags & SPI_XFER_BEGIN)
		msc313_isp_transaction_start(priv);

	/* The controller is half duplex */
	for (i = 0; i < bytes && !ret; i++) {
		if (txd)
			ret = msc313_isp_writebyte(priv, *txd++);
		else if (rxd)
			ret = msc313_isp_readbyte(priv, rxd++);
	}

	if (ret || (flags & SPI_XFER_END))
		msc313_isp_transaction_end(priv);

	return ret;
}

static int msc313_isp_set_speed(struct udevice *bus, uint speed)
{
	/* The clock is set once, at probe time */
	return 0;
}

static int msc313_isp_set_mode(struct udevice *bus, uint mode)
{
	/* The controller only does mode 0 */
	return 0;
}

static int msc313_isp_probe(struct udevice *bus)
{
	struct msc313_isp_priv *priv = dev_get_priv(bus);

	priv->regs = dev_read_addr_ptr(bus);
	if (!priv->regs)
		return -EINVAL;

	/* initially force the clock down to 54MHz */
	writew(VAL_SPI_CLKDIV_8, priv->regs + REG_SPI_CLKDIV);

	return 0;
}

static const struct dm_spi_ops msc313_isp_ops = {
	.xfer		= msc313_isp_xfer,
	.set_speed	= msc313_isp_set_speed,
	.set_mode	= msc313_isp_set_mode,
};

static const struct udevice_id msc313_isp_ids[] = {
	{ .compatible = "mstar,msc313-isp" },
	{ }
};

U_BOOT_DRIVER(msc313_isp) = {
	.name		= "msc313_isp",
	.id		= UCLASS_SPI,
	.of_match	= msc313_isp_ids,
	.ops		= &msc313_isp_ops,
	.priv_auto	= sizeof(struct msc313_isp_priv),
	.probe		= msc313_isp_probe,
};
