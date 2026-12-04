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

// Time to wait for the missing shards of an incomplete FEC block after the
// last data packet should have arrived: the time for the data shards plus the
// out-of-order grace.  Both inputs are milliseconds, so sum first and convert
// to microseconds once.  The previous caller added a millisecond term to a
// microsecond term and gave up ~20 ms early.
static inline uint64_t RtpaGetOosWaitTimeUs(int packetDurationMs,
                                            int dataShards,
                                            int oosWaitTimeMs)
{
    return ((uint64_t) packetDurationMs * dataShards + oosWaitTimeMs) * 1000;
}
