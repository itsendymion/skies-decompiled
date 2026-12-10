#ifndef AUDIO_STREAM_CALLBACK_H
#define AUDIO_STREAM_CALLBACK_H

typedef unsigned int (*StreamUpdateCallback)(void *first_buffer, unsigned int first_length,
                                             void *second_buffer, unsigned int second_length,
                                             unsigned int user);

typedef struct StreamAdpcmParameters {
    signed short coefficients[8][2];
} StreamAdpcmParameters;

unsigned int audio_stream_transfer_callback(void *first_buffer, unsigned int first_length,
                         void *second_buffer, unsigned int second_length, unsigned int user);

unsigned int fn_8026F33C(unsigned char priority, void *buffer, unsigned int samples,
                         unsigned int frequency, unsigned char volume, unsigned char pan,
                         unsigned char surround_pan, unsigned char auxiliary_a,
                         unsigned char auxiliary_b, unsigned char studio, unsigned int flags,
                         StreamUpdateCallback update, unsigned int user,
                         StreamAdpcmParameters *adpcm_parameters);

#endif
