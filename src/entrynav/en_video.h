/* EntryNav1 video output.
 *
 * Replaces the NBT's NVIDIA nmsdk / libKD / libwal path (src/android_auto/decoder/) with an
 * implementation on the Tegra display / compositor stack. H.264 Annex B handling and the
 * FFmpeg decode are reused; a Tegra hardware decoder is a later optimisation.
 *
 * Status: placeholder. See docs/ENTRYNAV-PORT.md.
 * SPDX-License-Identifier: GPL-3.0-only
 */
#ifndef ENTRYNAV_EN_VIDEO_H
#define ENTRYNAV_EN_VIDEO_H
/* TODO(entrynav): present decoded frames on the display, over or beside the native UI. */
#endif
