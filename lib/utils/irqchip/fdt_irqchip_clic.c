/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * CLIC v0.9 FDT irqchip driver: enables S-mode privilege selection
 * (cliccfg.nmbits=1) and delegates platform-selected sources to S-mode.
 * Per-chip source policy comes from match-table quirks data.
 */

#include <sbi/riscv_io.h>
#include <sbi/sbi_error.h>
#include <sbi_utils/fdt/fdt_helper.h>
#include <sbi_utils/irqchip/clic.h>
#include <sbi_utils/irqchip/fdt_irqchip.h>

struct clic_quirks {
	u32 smode_src_first;	/* first/last CLIC source delegated to S-mode */
	u32 smode_src_last;
};

static const struct clic_quirks esp_clic_quirks = {
	.smode_src_first = 16,	/* INTMTX-routed external slots */
	.smode_src_last  = 47,
};

static int irqchip_clic_cold_init(const void *fdt, int nodeoff,
				  const struct fdt_match *match)
{
	const struct clic_quirks *quirks = match->data;
	unsigned long base;
	uint64_t addr;
	u32 cfg, i;
	int rc;

	rc = fdt_get_node_addr_size(fdt, nodeoff, 0, &addr, NULL);
	if (rc)
		return rc;
	base = addr;

	if (!quirks)
		return SBI_EINVAL;

	cfg = readl((void *)base);
	writel((cfg & ~CLICCFG_NMBITS_MASK) | CLICCFG_NMBITS_1, (void *)base);

	cfg = readl((void *)base);
	if ((cfg & CLICCFG_NMBITS_MASK) != CLICCFG_NMBITS_1)
		return SBI_ENOTSUPP;

	/* Delegate the platform's peripheral sources: S-mode at max
	 * priority but masked (ie=0), left for S-mode to enable. */
	for (i = quirks->smode_src_first; i <= quirks->smode_src_last; i++)
		clic_set_source((void *)base, i,
				CLIC_ATTR_S_LEVEL, CLIC_CTL_MAX_PRIO, 0);

	return 0;
}

static const struct fdt_match irqchip_clic_match[] = {
	{ .compatible = "espressif,esp-clic", .data = &esp_clic_quirks },
	{ /* sentinel */ }
};

struct fdt_irqchip fdt_irqchip_clic = {
	.match_table = irqchip_clic_match,
	.cold_init = irqchip_clic_cold_init,
};
