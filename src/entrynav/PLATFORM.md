# EntryNav1 capability sheet

Fill this in during platform mapping, mostly from an offline firmware image. It drives
which features are buildable. "?" = not yet determined.

| Capability | Value | Notes |
|---|---|---|
| SoC | NVIDIA Tegra 3 (Cortex-A9, 32-bit ARM) | community-reported |
| Kernel / libc | ? | |
| init / userland layout | ? | |
| Display API (compositor, overlay plane?) | ? | gates video output |
| Audio output API | ? | ALSA? vendor DSP? |
| Microphone capture API | ? | |
| USB host / AOA / role-switch | ? | gates AA + CarPlay transport |
| iDrive controller bus + device node | ? | |
| Apple MFi auth chip present | ? | gates CarPlay |
| Instrument cluster / HUD transport | ? | |

When the display, audio, USB-host and input rows are known, Android Auto feasibility is
settled; the MFi row settles CarPlay.
