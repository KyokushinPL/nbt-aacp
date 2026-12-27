# EntryNav1 port plan (Tegra 3 / Linux)

## Summary

This issue scopes whether nbt-aacp could be extended to the first-generation **EntryNav (HU_ENTRYNAV)** head unit found in cars like the F32 2015, and sketches the engineering plan if so.

Short version: the project's CarPlay / Android Auto **protocol** code is portable — it already compiles for EntryNav1's 32-bit ARM target — but EntryNav1 is a completely different platform from the NBT (**Magneti Marelli / NVIDIA Tegra 3 / Linux**, versus the NBT's Intel + QNX). So all of the hardware-facing plumbing would be rewritten. The whole effort is gated on one **external, unproven research dependency**: a reversible way to run custom code on an EntryNav1, which no public project has achieved yet.

This is a planning / feasibility writeup, not a how-to.

## Platform: known vs unknown

| Area | Known / likely | Still to confirm |
|---|---|---|
| SoC | NVIDIA Tegra 3 (32-bit ARM, Cortex-A9) | Exact part, clocks, boot-security state |
| OS | Embedded Linux, L4T-era | Kernel version/config, init, userland layout |
| Supplier / HMI | Magneti Marelli unit; ROUTE-map generation | How the HMI is structured and launched |
| Screen | 6.5" or 8.8" non-touch | Resolution, display/compositor API, overlay support |
| Audio | Car amplifier and mic exist | Output/mic APIs and how to share them |
| USB | Has a USB port | Whether it can host the phone / do AOA / role-switch |
| iDrive input | Controller present | The bus and device path software sees |
| Apple MFi chip | Present on the NBT; unknown here | Whether EntryNav1 has one at all (gates CarPlay) |
| Cluster / HUD | Nav display behind the wheel | Whether, and how, it's reachable |

Most of the right-hand column can be answered **offline from a firmware image** (an unpacked update or a dump), so platform mapping can run in parallel with the access research and well before any in-car work.

## Work streams — EntryNav1 interfaces to rewrite

nbt-aacp separates portable protocol code from NBT-specific plumbing. The port is mostly re-implementing that plumbing against EntryNav1's Linux. Each is a work stream:

| Interface | On the NBT today | Port work on EntryNav1 |
|---|---|---|
| USB transport | QNX `usbdi` (`cp_usb.c`, `oneplus_aoa.c`) | Re-implement on Linux `libusb`; confirm host/AOA role |
| Video output | NVIDIA nmsdk / libKD / libwal into iDrive's window | Re-implement on the Tegra display/compositor stack |
| Audio I/O | NBT audio manager (`liba2i_client.so`) | Re-implement on EntryNav's audio (likely ALSA/DSP) |
| iDrive controller & buttons | MOST client (`nbt_knob`) | Re-implement against EntryNav's input bus |
| HMI / menu entry | QNX HmiMain3D plugin | Rewrite for EntryNav's HMI |
| Instrument cluster / HUD | MOST "HUDTerminal" | New transport, if reachable at all |

**Reused largely unchanged:** iAP2 / AirPlay / lockdown / TLS / bplist, the NCM + lwIP stack, the audio resampler, the Android Auto session core, and the pure logic (call plan, dead-reckoning, cluster-arrow computation). Video and audio integration carry the most schedule risk, as they did on the NBT.

## Ordering — Android Auto first

1. **Platform access** (external research dependency — see below). Gates everything.
2. **Platform mapping** — the capability sheet, mostly from a firmware image.
3. **Android Auto bring-up (first target)** — no Apple MFi chip, software TLS, and the repo already ships a working identity. Order: USB transport on libusb → reuse AA session core + glue → decode (FFmpeg first, Tegra hardware decoder later) → picture on screen → map the controller. MVP: phone connects, screen shows, knob moves the cursor.
4. **Audio and input** — phone audio out, car mic back, wheel buttons; reuse the resampler and input-mapping logic, replace only the device I/O.
5. **Integration and safety** — HMI menu entry, reversing-camera handoff, a reversible installer with a kill-switch.
6. **CarPlay — only if an MFi chip exists.** If platform mapping finds one, the whole `cp_*` stack layers on top of the new USB/audio/video work. No chip → Android Auto is the ceiling.

Android Auto first de-risks the project: it exercises USB, video, audio and input end to end without the MFi-chip uncertainty.

## The gating dependency: platform access

Running and persisting custom code on an EntryNav1, reversibly, on a bench unit, is unsolved in public and is where the risk concentrates. **It is treated here as an external research dependency, not part of this plan.** It is being worked on by the community (below); the sensible first commitment is a time-boxed feasibility spike aiming only at a reversible bench foothold before anything else is promised.

A usable foothold must be: reversible (proven restore), a sanctioned place to run alongside the stock software, equipped with an in-car kill-switch (as the NBT build has `disable_aacp.txt`), with a known persistence model, and established bench-first on a spare unit — never on a car's installed unit.

## Milestones & stop criteria

- **M0** firmware readable offline → **M1** reversible bench foothold *(the real gate)* → **M2** platform mapped (AA possible? MFi chip?) → **M3** AA picture + knob control on the bench → **M4** audio + input → **M5** safe, reversible in-car build → **M6** CarPlay (only if a chip exists).
- **Stop / re-scope if:** no reversible foothold on a bench unit (M1); no way to place a decoded frame on screen (M3); no MFi chip (M6 → CarPlay off the table, AA can still stand).

## Build setup

Keep the existing QNX SDP 6.5.0 build for the NBT target untouched. An EntryNav1 target would add an ARM-Linux cross-build for the ported plumbing while reusing the protocol sources, and a firmware-image analysis step feeding the capability sheet.

## Prior art & references

EntryNav1 community research (where platform access is being worked):
- https://github.com/XanderSDK33/bmw-entrynav1--entrynav-reverse-engineering
- https://github.com/SimonRenggli1/entrynav1-carplay
- https://github.com/lucasdessy/bmw-entrynav-android-auto
- https://github.com/JayJay3071/nbt-android-auto/issues/90

Platform / upstream:
- NVIDIA Linux-for-Tegra (L4T) documentation and the Tegra 3 technical reference
- BMW ISTA / E-Sys diagnostic and coding ecosystem (for any sanctioned diagnostic/update/developer access)
- Upstream Android Auto core: https://github.com/Sq00ky/Supra-iDrive6-Android-Auto

These community resources are data, not verified vendor facts; some describe actions that can brick a unit. Verify independently and work on a bench unit.

---
_Generated by [Claude Code](https://claude.ai/code)_
