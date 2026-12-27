# EntryNav1 port build helpers (src/entrynav).
#
# Native smoke test (needs libusb-1.0-dev):
#   make smoke && ./en_usb_smoke
#
# Cross-compile the backend for the EntryNav1 target (32-bit ARM). Supply a
# cross toolchain and the target sysroot, e.g.:
#   make arm ARM_CC="clang --target=arm-linux-gnueabihf -mcpu=cortex-a9" \
#            SYSROOT=/path/to/armhf-sysroot
#
# SPDX-License-Identifier: GPL-3.0-only

LIBUSB_INC ?= /usr/include/libusb-1.0
CC         ?= cc
CFLAGS     ?= -std=gnu11 -Wall -Wextra
LDFLAGS    ?=
LDLIBS     ?= -lusb-1.0
ARM_CC     ?= arm-linux-gnueabihf-gcc
SYSROOT    ?=

smoke: en_usb.c test_en_usb_smoke.c
	$(CC) $(CFLAGS) -I$(LIBUSB_INC) $(LDFLAGS) $^ $(LDLIBS) -o en_usb_smoke

arm: en_usb.c
	$(ARM_CC) $(CFLAGS) $(if $(SYSROOT),--sysroot=$(SYSROOT),) -I$(LIBUSB_INC) -c en_usb.c -o en_usb.arm.o

clean:
	rm -f en_usb_smoke en_usb.arm.o

.PHONY: smoke arm clean
