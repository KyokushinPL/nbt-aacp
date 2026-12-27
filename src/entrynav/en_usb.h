/* EntryNav1 USB transport - backend-neutral interface.
 *
 * Provides the operations the CarPlay / Android Auto protocol code needs from a
 * USB link to the phone, with no QNX types. The NBT backend lives in
 * src/carplay/cp_usb.c (QNX usbdi); the EntryNav backend is en_usb.c (libusb).
 * Wiring the shared protocol code to pick a backend by platform is a follow-up
 * that must be validated against the QNX build; this header defines the
 * EntryNav side only.
 *
 * SPDX-License-Identifier: GPL-3.0-only
 */
#ifndef ENTRYNAV_EN_USB_H
#define ENTRYNAV_EN_USB_H

#include <stddef.h>

typedef struct en_usb en_usb;           /* opaque device handle            */
typedef struct en_usb_pipe en_usb_pipe; /* opaque bulk pipe (one endpoint) */

enum {
    EN_USB_OK        =  0,
    EN_USB_ETIMEDOUT = -1,  /* transfer timed out   */
    EN_USB_EGONE     = -2,  /* device not present / unplugged */
    EN_USB_EIO       = -3,  /* other error          */
};

/* Open the phone (by vendor/product id), waiting up to wait_s seconds for it to
 * appear. *out is set on success. */
int  en_usb_open(en_usb **out, unsigned vid, unsigned pid, unsigned wait_s);

/* A pipe for one endpoint address (the 0x80 bit marks an IN endpoint). Returns
 * NULL on error. Owned by the device and freed by en_usb_close. */
en_usb_pipe *en_usb_pipe_get(en_usb *u, unsigned ep_addr);

/* One bulk transfer: IN reads up to n bytes into data, OUT writes n bytes from
 * data. ms is the timeout; *actual gets the bytes moved. Returns an EN_USB_* code. */
int  en_usb_xfer(en_usb_pipe *p, void *data, size_t n, unsigned ms, size_t *actual);

int  en_usb_gone(const en_usb *u);      /* nonzero once the device is gone */
void en_usb_close(en_usb *u);           /* close the device and free its pipes */

#endif /* ENTRYNAV_EN_USB_H */
