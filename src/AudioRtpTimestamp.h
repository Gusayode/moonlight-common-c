#pragma once

#include <stdint.h>

// Opus audio RTP timestamps are in 48 kHz samples.  AudioPacketDuration is in
// milliseconds, so FEC timestamp arithmetic must convert milliseconds to
// samples (240 samples per 5 ms packet, 480 per 10 ms packet).
#define AUDIO_RTP_TIMESTAMP_HZ 48000

static inline uint32_t RtpaGetTimestampIncrement(int packetDurationMs)
{
    return (uint32_t) ((AUDIO_RTP_TIMESTAMP_HZ / 1000) * packetDurationMs);
}
