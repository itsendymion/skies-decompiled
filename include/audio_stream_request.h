#ifndef AUDIO_STREAM_REQUEST_H
#define AUDIO_STREAM_REQUEST_H

#include <dolphin/types.h>

typedef struct AudioStreamChannel {
    char *filename;
    s16 sample_rate;
    u32 data_offset;
    u32 aligned_data_bytes;
    s16 coefficients[8][2];
} AudioStreamChannel;

typedef struct AudioStreamRequest {
    AudioStreamChannel channels[2];
} AudioStreamRequest;

#endif
