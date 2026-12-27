/* EntryNav1 (Tegra 3 / Linux) USB transport.
 *
 * Replaces the NBT's QNX usbdi layer (src/carplay/cp_usb.c, src/android_auto/oneplus_aoa.c)
 * with a libusb-based implementation. The protocol code above this layer (iAP2, AirPlay,
 * the Android Auto session) is reused unchanged from src/carplay and src/android_auto.
 *
 * Status: placeholder. See docs/ENTRYNAV-PORT.md. The platform-access research dependency
 * (external) must be resolved before any of this runs on hardware.
 *
 * SPDX-License-Identifier: GPL-3.0-only
 */
#ifndef ENTRYNAV_EN_USB_H
#define ENTRYNAV_EN_USB_H
/* TODO(entrynav): open the phone in host / AOA mode via libusb and expose bulk pipes
 * matching the interface the protocol code expects (see cp_usb.h). */
#endif
