#define DVDClose fn_8023A8E0
#include <dolphin/dvd.h>
#include <dolphin/os.h>

#include "audio_stream_request.h"

typedef struct AudioStreamPumpQueueStream AudioStreamPumpQueueStream;

struct AudioStreamPumpQueueStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    AudioStreamPumpQueueStream *partner_08;
    AudioStreamPumpQueueStream *partner_0C;
    void *owner_10;
    u8 first_14;
    u8 second_15;
    u8 pad_16[2];
    DVDFileInfo file_info_18;
    u32 handle_54;
    u8 pad_58[0x1C];
    s32 stopped_74;
    s32 pending_78;
    s32 release_7C;
};

typedef struct AudioStreamPumpQueuePool {
    AudioStreamPumpQueueStream slots_00[4];
    u32 next_200;
    BOOL saved_interrupts_204;
    u32 lock_depth_208;
} AudioStreamPumpQueuePool;

typedef struct AudioStreamPumpQueueCounter {
    u8 pad_00[4];
    s32 count_04;
    u8 pad_08[0x24];
} AudioStreamPumpQueueCounter;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). This function touches the slot
 * pool, the two channel records and the request counter; the other objects
 * only fix the retail layout. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static AudioStreamRequest audio_stream_requests[2];
static u8 lbl_80314A00[2][0xC0];
static AudioStreamPumpQueuePool audio_stream_pool;
static u8 lbl_80314D8C[0xC4];
static u8 lbl_80314E50[0x1E0];
static u8 sound_effect_slots[0x78];
static u8 lbl_803150A8[0x3C];
static u8 lbl_803150E4[0x3C];
static u8 sound_tracks[0x294];
static u8 lbl_803153B4[0x80];
static u8 music_request_set_aside[0x28];
static u8 music_request_pending[0x28];
static AudioStreamPumpQueueCounter music_request_current;

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80218DDC_tables(u32 which)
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
        return lbl_80314E50;
    }
    if (which == 7) {
        return sound_effect_slots;
    }
    if (which == 8) {
        return lbl_803150A8;
    }
    if (which == 9) {
        return lbl_803150E4;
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
        return music_request_pending;
    }
    return &music_request_current;
}

extern u32 audio_stream_channel_handles[2];
extern u32 music_sequence_handle;
extern s32 sound_track_loaded_count;

extern void fn_8026DBD4(u32 handle);
extern s32 sound_track_release(s32 mode);
extern void fn_802717C4(u32 handle);
extern void fn_8026FED4(u32 handle, u8 volume, u8 pan, u8 surround, u8 aux_a, u8 aux_b);

static inline void lock_pool(AudioStreamPumpQueuePool *pool)
{
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(AudioStreamPumpQueuePool *pool)
{
    if (pool->lock_depth_208 != 0) {
        if (--pool->lock_depth_208 == 0) {
            OSRestoreInterrupts(audio_stream_pool.saved_interrupts_204);
        }
    }
}

static inline u32 find_stream(u32 id)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        if (audio_stream_pool.slots_00[i].used_00 != 0 && id == audio_stream_pool.slots_00[i].id_04) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

static inline void stop_stream(AudioStreamPumpQueueStream *stream)
{
    if (stream->used_00 != 0 && stream->stopped_74 == 0) {
        fn_8026FED4(stream->handle_54, 0, stream->second_15, 0, 0, 0);
        stream->stopped_74 = 1;
        fn_802717C4(stream->handle_54);
        if (stream->pending_78 == 0) {
            DVDClose(&stream->file_info_18);
            stream->used_00 = 0;
        } else {
            stream->release_7C = 1;
        }
    }
}

static inline void stop_slot(u32 *slot)
{
    u32 found;
    u32 id;

    id = *slot;

    lock_pool(&audio_stream_pool);
    found = find_stream(id);
    if (found != 0xFFFFFFFF) {
        stop_stream(&audio_stream_pool.slots_00[found]);
        if (audio_stream_pool.slots_00[found].partner_08 != 0) {
            stop_stream(audio_stream_pool.slots_00[found].partner_08);
        }
        if (audio_stream_pool.slots_00[found].partner_0C != 0) {
            stop_stream(audio_stream_pool.slots_00[found].partner_0C);
        }
    }
    unlock_pool(&audio_stream_pool);
    *slot = 0xFFFFFFFF;
}

void audio_stream_pump_queue(void)
{
    if (music_request_current.count_04 == 0 && music_sequence_handle != 0xFFFFFFFF) {
        fn_8026DBD4(music_sequence_handle);
        music_sequence_handle = 0xFFFFFFFF;
    }
    do {
        if (sound_track_loaded_count <= 3) {
            break;
        }
    } while (sound_track_release(0) > 0);
    stop_slot(&audio_stream_channel_handles[0]);
    audio_stream_requests[0].channels[0].filename = 0;
    stop_slot(&audio_stream_channel_handles[1]);
    audio_stream_requests[1].channels[0].filename = 0;
}
