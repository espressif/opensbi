/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ESP32-S31 DMA cache maintenance for the external-memory (flash/PSRAM)
 * L1 cache, exposed to S-mode via the platform vendor SBI ecall.
 *
 * The flash and PSRAM share one cache controller with no fence.i/Zicbom
 * reach, so S-mode (Linux, U-Boot) delegates writeback/invalidate to these
 * M-mode helpers. The cache/flash-MMU *bring-up* is done earlier by the
 * U-Boot SPL, not here. Entry-point addresses come from the chip ROM
 * link map.
 */

#include <sbi/riscv_io.h>
#include <sbi/sbi_console.h>
#include <sbi/sbi_types.h>

#include "cache_mmu.h"
#include "config.h"
#include "rom.h"

/* True iff [vaddr, vaddr+size) lies wholly within the flash XIP window or
 * wholly within the PSRAM window (overflow-safe, no straddle). The ROM
 * Cache_*_Addr helpers fault M-mode on an out-of-window address, so the
 * vendor ecall provider must reject S-mode-supplied ranges that fail this
 * before dispatching any cache op. */
bool s31_cache_range_valid(u32 vaddr, u32 size)
{
	if (size == 0)
		return false;
	if (vaddr >= FLASH_START && size <= FLASH_SIZE &&
	    vaddr - FLASH_START <= FLASH_SIZE - size)
		return true;
	if (vaddr >= PSRAM_START && size <= PSRAM_SIZE &&
	    vaddr - PSRAM_START <= PSRAM_SIZE - size)
		return true;
	return false;
}

/* DMA cache maintenance over the external-memory (flash/PSRAM) L1 D-cache,
 * exposed to S-mode via the platform vendor SBI ecall (see platform.c). */
void s31_dcache_writeback(u32 vaddr, u32 size)
{
	if (size)
		ROM_Cache_WriteBack_Addr(CACHE_MAP_L1_DCACHE, vaddr, size);
}

void s31_dcache_invalidate(u32 vaddr, u32 size)
{
	if (size)
		ROM_Cache_Invalidate_Addr(CACHE_MAP_L1_DCACHE, vaddr, size);
}

void s31_dcache_writeback_invalidate(u32 vaddr, u32 size)
{
	if (!size)
		return;
	ROM_Cache_WriteBack_Addr(CACHE_MAP_L1_DCACHE, vaddr, size);
	ROM_Cache_Invalidate_Addr(CACHE_MAP_L1_DCACHE, vaddr, size);
}

/* Whole-cache D writeback (no invalidate), e.g. U-Boot's flush_dcache_all. */
void s31_dcache_writeback_all(void)
{
	ROM_Cache_WriteBack_All(CACHE_MAP_L1_DCACHE);
}

/* Whole-cache writeback-D + invalidate-I, for Linux flush_icache_all (no range). */
void s31_icache_sync_all(void)
{
	ROM_Cache_WriteBack_All(CACHE_MAP_L1_DCACHE);
	ROM_Cache_Invalidate_All(CACHE_MAP_L1_ICACHE);
}

/* Range variant, per exec page from flush_icache_pte. Flash is read-only (no
 * dirty DCache) so it only needs ICache invalidated; PSRAM exec pages need
 * writeback-D first. Skip vaddrs outside the windows (a bad ROM Cache_*_Addr
 * faults M-mode); per-page calls don't straddle the flash/PSRAM boundary. */
void s31_icache_sync_range(u32 vaddr, u32 size)
{
	bool in_flash = vaddr >= FLASH_START && vaddr - FLASH_START < FLASH_SIZE;
	bool in_psram = vaddr >= PSRAM_START && vaddr - PSRAM_START < PSRAM_SIZE;

	if (!size || (!in_flash && !in_psram))
		return;
	if (in_psram)
		s31_dcache_writeback(vaddr, size);
	ROM_Cache_Invalidate_Addr(CACHE_MAP_L1_ICACHE, vaddr, size);
}
