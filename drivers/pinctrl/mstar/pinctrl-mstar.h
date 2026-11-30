/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2019 Daniel Palmer
 */

#ifndef __PINCTRL_MSTAR_H
#define __PINCTRL_MSTAR_H

#include <linux/bitops.h>

#define REG_ETH_JTAG		0x3c

/* common group select registers and masks */
#define REG_ETH			REG_ETH_JTAG
#define MASK_ETH		BIT(2)

/* common pin group names */
#define GROUPNAME_ETH_MODE1	"eth_mode1"

/* common group function names */
#define FUNCTIONNAME_ETH	"eth"

#endif /* __PINCTRL_MSTAR_H */
