/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * FDT serial driver for the Espressif RISC-V UART.
 *
 * The actual register-level driver lives in lib/utils/serial/esp_uart.c
 * and is exposed via <sbi_utils/serial/esp_uart.h>. This file is the
 * thin glue that lets `platform/generic/`'s fdt_serial_init() pick the
 * UART up from the device tree, the same way fdt_serial_uart8250.c
 * does it for the 8250.
 */

#include <sbi_utils/fdt/fdt_helper.h>
#include <sbi_utils/serial/esp_uart.h>
#include <sbi_utils/serial/fdt_serial.h>

static int serial_espressif_init(const void *fdt, int nodeoff,
				 const struct fdt_match *match)
{
	struct platform_uart_data uart = { 0 };
	int rc;

	rc = fdt_parse_uart_node(fdt, nodeoff, &uart);
	if (rc)
		return rc;

	return esp_uart_init(uart.addr);
}

static const struct fdt_match serial_espressif_match[] = {
	{ .compatible = "esp,uart0" },
	{ /* sentinel */ }
};

const struct fdt_driver fdt_serial_espressif = {
	.match_table = serial_espressif_match,
	.init = serial_espressif_init,
};
