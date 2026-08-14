/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ESP32-S31 memory map.
 */

#ifndef _ESP32S31_CONFIG_H_
#define _ESP32S31_CONFIG_H_

#define HP_RAM_START   (0x2F000000U)
#define HP_RAM_SIZE    (0x80000U)        /* 512 KB unified IRAM/DRAM */

#define PSRAM_START    (0x50000000U)
#define PSRAM_SIZE     (0x04000000U)     /* 64 MB virtual window */

#define FLASH_START    (0x40000000U)
#define FLASH_SIZE     (0x04000000U)     /* 64 MB virtual cache window */

#endif /* _ESP32S31_CONFIG_H_ */
