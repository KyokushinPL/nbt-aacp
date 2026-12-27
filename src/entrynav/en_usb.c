/* EntryNav1 USB transport on libusb. See en_usb.h.
 *
 * Status: transport skeleton. It initialises libusb, finds and opens the phone,
 * and wraps bulk transfers. The CarPlay / AOA role bring-up (selecting the
 * configuration and claiming the multiplexor and NCM interfaces, mirroring
 * cp_usb.c's QNX bring-up) is marked TODO and needs a real device on a bench
 * unit to complete. There is no car-side logic here.
 *
 * SPDX-License-Identifier: GPL-3.0-only
 */
#include "en_usb.h"

#include <libusb.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define EN_USB_MAX_PIPES 8

struct en_usb_pipe {
    libusb_device_handle *h;
    unsigned char ep;
    int in;
};

struct en_usb {
    libusb_context *ctx;
    libusb_device_handle *h;
    struct en_usb_pipe *pipes[EN_USB_MAX_PIPES];
    int npipes;
    int gone;
};

static void sleep_ms(long ms)
{
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000L * 1000L };
    nanosleep(&ts, NULL);
}

int en_usb_open(en_usb **out, unsigned vid, unsigned pid, unsigned wait_s)
{
    if (!out)
        return EN_USB_EIO;
    en_usb *u = calloc(1, sizeof *u);
    if (!u)
        return EN_USB_EIO;
    if (libusb_init(&u->ctx) != 0) {
        free(u);
        return EN_USB_EIO;
    }

    time_t deadline = time(NULL) + (time_t)wait_s;
    do {
        u->h = libusb_open_device_with_vid_pid(u->ctx, (uint16_t)vid, (uint16_t)pid);
        if (u->h)
            break;
        sleep_ms(100);
    } while (time(NULL) <= deadline);

    if (!u->h) {
        libusb_exit(u->ctx);
        free(u);
        return EN_USB_EGONE;
    }

    /* TODO(entrynav): select the CarPlay/AOA configuration and claim the
     * multiplexor and NCM interfaces, mirroring cp_usb.c's QNX bring-up. */
    libusb_set_auto_detach_kernel_driver(u->h, 1);

    *out = u;
    return EN_USB_OK;
}

en_usb_pipe *en_usb_pipe_get(en_usb *u, unsigned ep_addr)
{
    if (!u || !u->h || u->npipes >= EN_USB_MAX_PIPES)
        return NULL;
    en_usb_pipe *p = calloc(1, sizeof *p);
    if (!p)
        return NULL;
    p->h = u->h;
    p->ep = (unsigned char)ep_addr;
    p->in = (ep_addr & 0x80U) ? 1 : 0;
    u->pipes[u->npipes++] = p;
    return p;
}

int en_usb_xfer(en_usb_pipe *p, void *data, size_t n, unsigned ms, size_t *actual)
{
    if (actual)
        *actual = 0;
    if (!p)
        return EN_USB_EIO;
    int moved = 0;
    int r = libusb_bulk_transfer(p->h, p->ep, (unsigned char *)data, (int)n, &moved,
                                 ms);
    if (actual)
        *actual = (size_t)(moved < 0 ? 0 : moved);
    switch (r) {
    case 0:                      return EN_USB_OK;
    case LIBUSB_ERROR_TIMEOUT:   return EN_USB_ETIMEDOUT;
    case LIBUSB_ERROR_NO_DEVICE: return EN_USB_EGONE;
    default:                     return EN_USB_EIO;
    }
}

int en_usb_gone(const en_usb *u)
{
    return u ? u->gone : 1;
}

void en_usb_close(en_usb *u)
{
    int i;
    if (!u)
        return;
    for (i = 0; i < u->npipes; i++)
        free(u->pipes[i]);
    if (u->h)
        libusb_close(u->h);
    if (u->ctx)
        libusb_exit(u->ctx);
    free(u);
}
