/* Host smoke test for the EntryNav libusb backend. Needs no phone and no car: it
 * checks that libusb initialises and enumerates, and that en_usb_open returns a
 * clean EN_USB_EGONE when the target device is absent (the expected result in a
 * bare container). Build and run:
 *   gcc -std=gnu11 -Wall -Wextra -I<libusb include> \
 *       src/entrynav/en_usb.c src/entrynav/test_en_usb_smoke.c \
 *       /usr/lib/x86_64-linux-gnu/libusb-1.0.so.0 -o /tmp/en_usb_smoke
 * SPDX-License-Identifier: GPL-3.0-only
 */
#include "en_usb.h"

#include <libusb.h>
#include <stdio.h>

int main(void)
{
    libusb_context *ctx = NULL;
    if (libusb_init(&ctx) != 0) {
        printf("FAIL: libusb_init\n");
        return 1;
    }
    libusb_device **list = NULL;
    ssize_t n = libusb_get_device_list(ctx, &list);
    printf("libusb initialised; %zd USB device(s) visible\n", n < 0 ? (ssize_t)0 : n);
    if (list)
        libusb_free_device_list(list, 1);
    libusb_exit(ctx);

    /* Apple vendor id; no device present here, so expect a clean EN_USB_EGONE. */
    en_usb *u = NULL;
    int r = en_usb_open(&u, 0x05ac, 0x12a8, 0);
    printf("en_usb_open(no device) -> %d (expect %d = EN_USB_EGONE)\n", r, EN_USB_EGONE);
    if (r == EN_USB_OK)
        en_usb_close(u);

    int ok = (r == EN_USB_EGONE);
    printf("%s\n", ok ? "SMOKE PASS" : "SMOKE UNEXPECTED");
    return ok ? 0 : 2;
}
