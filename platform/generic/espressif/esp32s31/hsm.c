/*
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <sbi/riscv_asm.h>
#include <sbi/riscv_io.h>
#include <sbi/sbi_error.h>
#include <sbi/sbi_hsm.h>

#include "platform.h"

#include "rom.h"

/* HP_SYS_CLKRST_HPCORE1_CTRL0 */
#define S31_HPCORE1_CTRL0_REG		0x20587020U
#define S31_HPCORE1_CLIC_CLK_EN		(1U << 0)
#define S31_HPCORE1_CPU_CLK_EN		(1U << 1)
#define S31_HPCORE1_GLOBAL_RST_EN	(1U << 2)

/*
 * PMU_CPU_STALL_SW_REG (DR_REG_PMU_BASE + 0x1ec). HPCORE1's stall code is
 * bits[23:16] (core0's is bits[31:24]). Magic values per IDF
 * hal/cpu_utility_ll.h: 0x86 stalls, 0xFF releases. Note this is NOT
 * LP_AONCLKRST_HPCORE1_RESET_CTRL_REG
 */
#define S31_PMU_CPU_STALL_SW_REG	0x207041ECU
#define S31_HART1_STALL_SHIFT		16
#define S31_HART1_STALL_MASK		(0xFFU << S31_HART1_STALL_SHIFT)
#define S31_HART1_UNSTALL_CODE		(0xFFU << S31_HART1_STALL_SHIFT)

static int s31_hart_start(u32 hartid, ulong saddr)
{
	u32 v;

	if (hartid != 1)
		return SBI_EINVAL;

	ROM_Ets_Set_Cpu_Boot_Addr(0);

	/* Release the software stall (RMW: core0's code shares this word). */
	v = readl((void *)S31_PMU_CPU_STALL_SW_REG);
	v = (v & ~S31_HART1_STALL_MASK) | S31_HART1_UNSTALL_CODE;
	writel(v, (void *)S31_PMU_CPU_STALL_SW_REG);

	/* Clocks on, then reset off. RMW to preserve sticky bits. */
	v = readl((void *)S31_HPCORE1_CTRL0_REG);
	v |= S31_HPCORE1_CLIC_CLK_EN | S31_HPCORE1_CPU_CLK_EN;
	v &= ~S31_HPCORE1_GLOBAL_RST_EN;
	writel(v, (void *)S31_HPCORE1_CTRL0_REG);

	ROM_Ets_Set_Cpu_Boot_Addr(saddr);

	return 0;
}

static int s31_hart_stop(void)
{
	u32 v;

	if (current_hartid() != 1)
		return SBI_ENOTSUPP;

	v = readl((void *)S31_HPCORE1_CTRL0_REG);
	v &= ~(S31_HPCORE1_CLIC_CLK_EN | S31_HPCORE1_CPU_CLK_EN);
	v |= S31_HPCORE1_GLOBAL_RST_EN;
	writel(v, (void *)S31_HPCORE1_CTRL0_REG);

	while (1)
		wfi();
}

static const struct sbi_hsm_device s31_hsm = {
	.name		= "esp32s31-hsm",
	.hart_start	= s31_hart_start,
	.hart_stop	= s31_hart_stop,
};

void s31_hsm_register(void)
{
	sbi_hsm_set_device(&s31_hsm);
}
