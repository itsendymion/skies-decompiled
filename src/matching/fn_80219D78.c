#include "audio_stream_callback.h"

#include "audio_heap_hooks.h"

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct AudioSystemStartReverb {
    u8 pad_000[0x1C4];
    u8 enabled_1C4;
    u8 pad_1C5[3];
    f32 value_1C8;
    f32 value_1CC;
    f32 value_1D0;
    f32 value_1D4;
    f32 value_1D8;
    f32 value_1DC;
} AudioSystemStartReverb;

typedef struct AudioSystemStartChorus {
    u8 pad_00[0x90];
    s32 value_90;
    s32 value_94;
    s32 value_98;
} AudioSystemStartChorus;

typedef struct AudioSystemStartStream {
    u8 active_00;
    u8 pad_01[0x53];
    u32 handle_54;
    u8 pad_58[8];
    void *buffer_60;
    u32 size_64;
    u32 samples_68;
    u8 pad_6C[0x14];
} AudioSystemStartStream;

typedef struct AudioSystemStartStreams {
    AudioSystemStartStream stream[4];
    s32 field_200;
    s32 field_204;
    s32 field_208;
} AudioSystemStartStreams;

typedef struct AudioSystemStartTrack {
    u8 pad_00[0x10];
    s32 state_10;
    u8 pad_14[0x28];
} AudioSystemStartTrack;

typedef struct AudioSystemStartSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} AudioSystemStartSlot;

typedef struct AudioSystemStartRequest {
    u8 pad_00[4];
    u32 count_04;
    u8 pad_08[0x20];
} AudioSystemStartRequest;

typedef struct AudioSystemStartCounter {
    u8 pad_00[4];
    u32 count_04;
    u8 pad_08[0x24];
} AudioSystemStartCounter;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). This function initialises most of
 * them; the others only fix the retail layout. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static u8 audio_stream_requests[2][0x60];
static u8 lbl_80314A00[2][0xC0];
static AudioSystemStartStreams audio_stream_pool;
static u8 lbl_80314D8C[0x28];
static AudioSystemStartChorus lbl_80314DB4;
static AudioSystemStartReverb lbl_80314E50;
static AudioSystemStartSlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static AudioSystemStartTrack sound_tracks[11];
static u8 lbl_803153B4[0x80];
static u8 music_request_set_aside[0x28];
static AudioSystemStartRequest music_request_pending;
static AudioSystemStartCounter music_request_current;

extern s32 heap_current_index;
extern s32 audio_stream_channel_handles[2];
extern s32 audio_stream_fade_frames;
extern s32 audio_stream_channel_next;
extern s32 sound_track_loaded_count;
extern s32 sound_track_loading;
extern s32 music_sequence_handle;
extern s32 music_set_aside_handle;
extern s32 sound_effect_last_this_frame;
extern s32 sound_initialised;
extern char audio_system_start_path[];

extern void fn_802420F4(void *buffer, u32 size);
extern void fn_80243C04(void);
extern void fn_80241AB4(s32 mode);
extern s32 fn_8028134C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_802856C4(void *reverb);
extern s32 fn_80286CC0(void *chorus);
extern void fn_80285610(void);
extern void fn_80286A04(void);
extern void fn_8026DFA4(u8 studio, void *aux_a, void *user_a, u8 midi_a, u32 sequence_a, void *aux_b, void *user_b, u8 midi_b, u32 sequence_b);
extern void fn_8026DE58(u32 arg0, u32 arg1, u32 arg2);
extern void *heap_allocate_zeroed(s32 heap, u32 size);
extern void sound_track_load_stream(const char *name, void *buffer);
extern s32 sound_bank_complete_load(void);
extern s32 disc_error_message_for_status(void);
extern s32 disc_error_show_until_recovered(void);

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80219D78_tables(u32 which)
{
    if (which == 0) {
        return audio_stream_right_names;
    }
    if (which == 1) {
        return lbl_80314900;
    }
    if (which == 2) {
        return audio_stream_requests;
    }
    if (which == 3) {
        return lbl_80314A00;
    }
    if (which == 4) {
        return &audio_stream_pool;
    }
    if (which == 5) {
        return lbl_80314D8C;
    }
    if (which == 6) {
        return &lbl_80314DB4;
    }
    if (which == 7) {
        return &lbl_80314E50;
    }
    if (which == 8) {
        return sound_effect_slots;
    }
    if (which == 9) {
        return lbl_803150A8;
    }
    if (which == 10) {
        return sound_tracks;
    }
    if (which == 11) {
        return lbl_803153B4;
    }
    if (which == 12) {
        return music_request_set_aside;
    }
    if (which == 13) {
        return &music_request_pending;
    }
    return &music_request_current;
}

void audio_system_start(void)
{
    AudioHeapHooks pair = { audio_system_allocate_hook, audio_system_free_hook };
    u32 n;
    s32 i;
    AudioSystemStartStream *stream;

    fn_802420F4(lbl_803153B4, 0x20);
    fn_80243C04();
    fn_80241AB4(0);
    fn_802843E8(&pair);
    fn_8028134C(0x40, 0x3C, 4, 1, 0, 0x800000);
    lbl_80314E50.enabled_1C4 = 0;
    lbl_80314E50.value_1D0 = 3.5f;
    lbl_80314E50.value_1D8 = 0.0f;
    lbl_80314E50.value_1D4 = 0.5f;
    lbl_80314E50.value_1C8 = 0.5f;
    lbl_80314E50.value_1DC = 0.0f;
    lbl_80314E50.value_1CC = 0.8f;
    fn_802856C4(&lbl_80314E50);
    lbl_80314DB4.value_90 = 0xF;
    lbl_80314DB4.value_94 = 0;
    lbl_80314DB4.value_98 = 0x1F4;
    fn_80286CC0(&lbl_80314DB4);
    fn_8026DFA4(0, fn_80285610, &lbl_80314E50, 0xFF, 0, fn_80286A04, &lbl_80314DB4, 0xFF, 0);
    fn_8026DE58(0x7F, 0, 0xFF);
    stream = audio_stream_pool.stream;
    for (n = 0; n < 4; n++, stream++) {
        stream->active_00 = 0;
        stream->buffer_60 = heap_allocate_zeroed(heap_current_index, 0x6280);
        stream->size_64 = 0x6280;
        stream->samples_68 = 0xAC60;
        stream->handle_54 = fn_8026F33C(0xFF, stream->buffer_60, stream->samples_68, 0xAC44, 0, 0x40, 0, 0, 0, 0, 0x30001, audio_stream_transfer_callback, (u32)stream, 0);
    }
    audio_stream_pool.field_200 = 0;
    audio_stream_channel_handles[0] = -1;
    audio_stream_pool.field_208 = 0;
    audio_stream_channel_handles[1] = -1;
    audio_stream_fade_frames = 0;
    audio_stream_channel_next = 0;
    for (i = 0; i < 11; i++) {
        sound_tracks[i].state_10 = -6;
    }
    sound_track_loaded_count = 0;
    sound_track_loading = 0;
    music_sequence_handle = -1;
    music_set_aside_handle = -1;
    music_request_current.count_04 = 0;
    music_request_pending.count_04 = 0;
    for (i = 0; i < 6; i++) {
        sound_effect_slots[i].handle_00 = -1;
        sound_effect_slots[i].age_08 = 10000;
    }
    sound_effect_last_this_frame = 0;
    sound_initialised = 1;
    sound_track_load_stream(audio_system_start_path, 0);
    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
}
