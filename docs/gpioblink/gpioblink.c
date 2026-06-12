// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2023 Andreas Klinger <ak@it-klinger.de>
 *
 * gpioblink.c: blinking leds
 *
 * Blink with two leds for the purpose of demonstrating realtime behavior
 * of the scheduler.
 *
 * Make use of /dev/gpiochipN:
 *
 * on phyboard WEGA:
 * platform/481ac000.gpio
 *   gpiochip2    nr: 18
 *   gpiochip2    nr: 19
 *
 * on phyboard LYRA:
 * platform/600000.gpio
 *   gpiochip2    nr: 13
 *   gpiochip2    nr: 32
 *
 * on beagle bone black:
 * platform/481ac000.gpio
 *   gpiochip0    nr: 21
 *   gpiochip0    nr: 22
 *
 * Check with gpioinfo and/or in file /sys/kernel/debug/gpio if leds are located
 * on a different chip and/or line
 *   --> adjust node name
 */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <error.h>
#include <string.h>
#include <fcntl.h>
#include <getopt.h>
#include <sys/ioctl.h>
#include <linux/gpio.h>

int main(int argn, char* argv[], char* envp[])
{
	int ret, i, fd;
	struct gpiohandle_request req;
	struct gpiohandle_data data;

	fd = open("/dev/gpiochip1", O_RDWR, 0);
	if (fd == -1)
		error(1, errno, "open()");

	req.flags = GPIOHANDLE_REQUEST_OUTPUT;
	strncpy(req.consumer_label, "blink", sizeof(req.consumer_label)-1);
	memset(req.default_values, 0, sizeof(req.default_values));
	req.lines = 2;
	req.lineoffsets[0] = 18;
	req.lineoffsets[1] = 19;

	ret = ioctl(fd, GPIO_GET_LINEHANDLE_IOCTL, &req);
	if (ret == -1)
		error(1, errno, "ioctl(GET)");

	for (i = 0; ;) {
		data.values[i % 2] = 1;
		data.values[++i % 2] = 0;

		ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
		if (ret == -1)
			error(1, errno, "ioctl(SET)");
	}

	close(fd);
	return 0;
}

