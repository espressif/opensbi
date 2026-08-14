/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ESP32-S31 DMA cache maintenance for the flash/PSRAM L1 cache, exposed
 * to S-mode via the platform vendor SBI ecall.
 */

#ifndef _ESP32S31_CACHE_MMU_H_
#define _ESP32S31_CACHE_MMU_H_

#include <sbi/sbi_types.h>

/* True iff [vaddr, vaddr+size) lies wholly inside the flash or PSRAM window. */
bool s31_cache_range_valid(u32 vaddr, u32 size);

void s31_dcache_writeback(u32 vaddr, u32 size);
void s31_dcache_invalidate(u32 vaddr, u32 size);
void s31_dcache_writeback_invalidate(u32 vaddr, u32 size);

/* Whole-cache writeback, e.g. before U-Boot jumps to a kernel. */
void s31_dcache_writeback_all(void);

/* I-cache sync for Linux flush_icache. */
void s31_icache_sync_all(void);
void s31_icache_sync_range(u32 vaddr, u32 size);

#endif /* _ESP32S31_CACHE_MMU_H_ */
