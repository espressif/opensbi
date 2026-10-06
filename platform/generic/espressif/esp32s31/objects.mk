#
# SPDX-License-Identifier: BSD-2-Clause
#
# ESP32-S31 (RV32 CLIC) generic platform_override module + boot layout.
# Everything here is gated on CONFIG_PLATFORM_ESPRESSIF_ESP32S31 because
# the generic build discovers every objects.mk unconditionally.
#

ifeq ($(CONFIG_PLATFORM_ESPRESSIF_ESP32S31),y)

carray-platform_override_modules-y += esp32s31
platform-objs-y += espressif/esp32s31/esp32s31.o
platform-objs-y += espressif/esp32s31/cache_mmu.o
platform-objs-y += espressif/esp32s31/apm.o
platform-objs-y += espressif/esp32s31/hsm.o

FW_TEXT_START    = 0x2F000000

endif
