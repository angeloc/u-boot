// SPDX-License-Identifier: GPL-2.0
/*
 * MStar/SigmaStar pin controller
 *
 * Copyright (C) 2019 Daniel Palmer
 */

#include <dm.h>
#include <asm/io.h>
#include <dm/pinctrl.h>
#include <linux/bitops.h>
#include <linux/kernel.h>
#include <linux/string.h>

#include "pinctrl-mstar.h"

/* The registers are 16 bits wide, there is one every 4 bytes */
struct mstar_pinctrl_priv {
	void __iomem *regs;
};

struct mstar_pinctrl_selector {
	const char *groupname;
	const u16 val;
};

struct mstar_pinctrl_function {
	const char *name;
	const unsigned int reg;
	const u16 mask;
	const struct mstar_pinctrl_selector *selectors;
	unsigned int numselectors;
};

struct mstar_pinctrl_data {
	const struct mstar_pinctrl_function *functions;
	unsigned int numfunctions;
	const char * const *groupnames;
	unsigned int numgroupnames;
};

static const char * const ssd20xd_group_names[] = {
	GROUPNAME_ETH_MODE1,
};

static const struct mstar_pinctrl_selector selectors_eth[] = {
	{ .groupname = GROUPNAME_ETH_MODE1, .val = BIT(2) },
};

static const struct mstar_pinctrl_function ssd20xd_functions[] = {
	{
		.name = FUNCTIONNAME_ETH,
		.reg = REG_ETH,
		.mask = MASK_ETH,
		.selectors = selectors_eth,
		.numselectors = ARRAY_SIZE(selectors_eth),
	},
};

static const struct mstar_pinctrl_data ssd20xd_data = {
	.functions = ssd20xd_functions,
	.numfunctions = ARRAY_SIZE(ssd20xd_functions),
	.groupnames = ssd20xd_group_names,
	.numgroupnames = ARRAY_SIZE(ssd20xd_group_names),
};

static const struct mstar_pinctrl_data *mstar_pinctrl_data(struct udevice *dev)
{
	return (const struct mstar_pinctrl_data *)dev_get_driver_data(dev);
}

static int mstar_pinctrl_get_groups_count(struct udevice *dev)
{
	return mstar_pinctrl_data(dev)->numgroupnames;
}

static const char *mstar_pinctrl_get_group_name(struct udevice *dev,
						unsigned int selector)
{
	return mstar_pinctrl_data(dev)->groupnames[selector];
}

static int mstar_pinctrl_get_functions_count(struct udevice *dev)
{
	return mstar_pinctrl_data(dev)->numfunctions;
}

static const char *mstar_pinctrl_get_function_name(struct udevice *dev,
						   unsigned int selector)
{
	return mstar_pinctrl_data(dev)->functions[selector].name;
}

static int mstar_pinctrl_pinmux_group_set(struct udevice *dev,
					  unsigned int group_selector,
					  unsigned int func_selector)
{
	struct mstar_pinctrl_priv *priv = dev_get_priv(dev);
	const struct mstar_pinctrl_data *data = mstar_pinctrl_data(dev);
	const struct mstar_pinctrl_function *function =
		&data->functions[func_selector];
	const char *groupname = data->groupnames[group_selector];
	const struct mstar_pinctrl_selector *selector;
	unsigned int i;

	for (i = 0; i < function->numselectors; i++) {
		selector = &function->selectors[i];
		if (!strcmp(groupname, selector->groupname)) {
			clrsetbits_le16(priv->regs + function->reg,
					function->mask, selector->val);
			return 0;
		}
	}

	return -EINVAL;
}

static const struct pinctrl_ops mstar_pinctrl_ops = {
	.get_groups_count = mstar_pinctrl_get_groups_count,
	.get_group_name = mstar_pinctrl_get_group_name,
	.get_functions_count = mstar_pinctrl_get_functions_count,
	.get_function_name = mstar_pinctrl_get_function_name,
	.pinmux_group_set = mstar_pinctrl_pinmux_group_set,
	.set_state = pinctrl_generic_set_state,
};

static int mstar_pinctrl_probe(struct udevice *dev)
{
	struct mstar_pinctrl_priv *priv = dev_get_priv(dev);

	priv->regs = dev_read_addr_ptr(dev);
	if (!priv->regs)
		return -EINVAL;

	return 0;
}

static const struct udevice_id mstar_pinctrl_ids[] = {
	{ .compatible = "sstar,ssd20xd-pinctrl", .data = (ulong)&ssd20xd_data },
	{ }
};

U_BOOT_DRIVER(pinctrl_mstar) = {
	.name		= "pinctrl_mstar",
	.id		= UCLASS_PINCTRL,
	.of_match	= mstar_pinctrl_ids,
	.ops		= &mstar_pinctrl_ops,
	.probe		= mstar_pinctrl_probe,
	.priv_auto	= sizeof(struct mstar_pinctrl_priv),
};
