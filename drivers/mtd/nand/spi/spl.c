// SPDX-License-Identifier: GPL-2.0+
/*
 * SPI NAND backend of the SPL NAND loader, see common/spl/spl_nand.c
 *
 * Copyright (c) 2020 Daniel Palmer <daniel@thingy.jp>
 */

#include <dm.h>
#include <nand.h>
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/mtd/mtd.h>

static struct mtd_info *mtd;

void nand_init(void)
{
	struct udevice *dev;
	int ret;

	if (mtd)
		return;

	ret = uclass_get_device_by_driver(UCLASS_MTD, DM_DRIVER_GET(spinand),
					  &dev);
	if (ret) {
		printf("SPI NAND: probe failed: %d\n", ret);
		return;
	}

	mtd = dev_get_uclass_priv(dev);
}

void nand_deselect(void)
{
}

unsigned int nand_page_size(void)
{
	return mtd ? mtd->writesize : 1;
}

/*
 * The image is read in more than one go, header first. Move an offset
 * inside the image past the bad blocks between the start of the image
 * and that offset, so that all the reads skip the same blocks.
 */
u32 nand_spl_adjust_offset(u32 sector, u32 offs)
{
	unsigned int block, lastblock;

	if (!mtd)
		return offs;

	block = sector / mtd->erasesize;
	lastblock = (sector + offs) / mtd->erasesize;

	while (block <= lastblock) {
		if (mtd_block_isbad(mtd, (loff_t)block * mtd->erasesize)) {
			offs += mtd->erasesize;
			lastblock++;
		}

		block++;
	}

	return offs;
}

int nand_spl_load_image(u32 offs, unsigned int size, void *dst)
{
	size_t retlen;
	int ret;

	if (!mtd)
		return -ENODEV;

	while (size) {
		u32 blockoffs = offs % mtd->erasesize;
		unsigned int len = min(size, mtd->erasesize - blockoffs);

		if (offs >= mtd->size)
			return -EINVAL;

		if (mtd_block_isbad(mtd, offs - blockoffs)) {
			offs += mtd->erasesize;
			continue;
		}

		/* -EUCLEAN: bitflips were corrected, the data is good */
		ret = mtd_read(mtd, offs, len, &retlen, dst);
		if (ret && ret != -EUCLEAN)
			return ret;

		offs += len;
		dst += len;
		size -= len;
	}

	return 0;
}
