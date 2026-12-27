# EntryNav1 port (src/entrynav)

Linux platform bindings for porting nbt-aacp to the first-generation EntryNav
(HU_ENTRYNAV) head unit — Magneti Marelli, NVIDIA Tegra 3, embedded Linux.

See [`docs/ENTRYNAV-PORT.md`](../../docs/ENTRYNAV-PORT.md) for the full plan.

## What lives here

The CarPlay / Android Auto **protocol** code is reused unchanged from `src/carplay`
and `src/android_auto` (it already compiles for 32-bit ARM). This directory holds only
the EntryNav1 platform bindings that replace the NBT's QNX / MOST / NVIDIA plumbing:

| Stub | Replaces (NBT) | Backend on EntryNav1 |
|---|---|---|
| `en_usb.h` | QNX usbdi (`cp_usb.c`, `oneplus_aoa.c`) | libusb |
| `en_audio.h` | `liba2i_client.so` | ALSA / vendor DSP (TBD) |
| `en_video.h` | NVIDIA nmsdk / libKD / libwal | Tegra display stack (TBD) |
| `en_input.h` | MOST `nbt_knob` | EntryNav input bus (TBD) |
| `en_hmi.h` | QNX HmiMain3D plugin | EntryNav HMI (TBD) |
| `en_platform.h` | — | capability sheet (see `PLATFORM.md`) |

## Order of work (Android Auto first)

Android Auto is the first target: it needs no Apple MFi chip and authenticates in
software, and the repo already ships a working TLS identity. The USB transport
(`en_usb`) is the first binding to bring up, then video, then audio and input.
CarPlay follows only if the platform has an Apple authentication chip.

## Prerequisite (external)

Nothing here runs until there is a reversible way to run and persist custom code on an
EntryNav1 unit. That is an open research dependency tracked outside this repo; see
`docs/ENTRYNAV-PORT.md` for the community projects working on it. Build and test these
bindings on a bench unit, never a car's installed head unit.

## Building

The NBT target keeps its QNX SDP 6.5.0 build (`scripts/build_all.py`). The EntryNav1
target is a separate ARM-Linux cross-build that compiles the reused protocol sources
plus these bindings; it will be added as the first binding lands.
