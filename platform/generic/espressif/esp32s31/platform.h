/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ESP32-S31 platform_override module declarations.
 */

#ifndef _ESP32S31_PLATFORM_H_
#define _ESP32S31_PLATFORM_H_

void s31_apm_init(void);
void s31_tee_supervisor_priv_sel_to_m(void);

/* hsm.c -- hart 1 (CPU1) start and stop for SMP. */
void s31_hsm_register(void);

#endif /* _ESP32S31_PLATFORM_H_ */
