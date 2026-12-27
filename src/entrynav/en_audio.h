/* EntryNav1 audio I/O.
 *
 * Replaces the NBT audio manager client (src/carplay/cp_a2i.h / liba2i_client.so) with an
 * implementation on EntryNav's own audio path (likely ALSA or a vendor DSP interface).
 * The resampler (src/carplay/hq_resample.h) and mixing logic are reused unchanged.
 *
 * Status: placeholder. See docs/ENTRYNAV-PORT.md.
 * SPDX-License-Identifier: GPL-3.0-only
 */
#ifndef ENTRYNAV_EN_AUDIO_H
#define ENTRYNAV_EN_AUDIO_H
/* TODO(entrynav): output a 48 kHz stereo stream to the amplifier and capture the car mic,
 * sharing the device with the unit's own audio. */
#endif
