typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AudioManagerStreamShutdownStream AudioManagerStreamShutdownStream;

struct AudioManagerStreamShutdownStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    AudioManagerStreamShutdownStream *partner_08;
    AudioManagerStreamShutdownStream *partner_0C;
    void *owner_10;
    u8 first_14;
    u8 second_15;
    u8 pad_16[2];
    u8 file_info_18[0x3C];
    void *handle_54;
    u8 pad_58[0x1C];
    s32 stopped_74;
    s32 pending_78;
    s32 release_7C;
};

typedef struct AudioManagerStreamShutdownPool {
    AudioManagerStreamShutdownStream slots_00[4];
    u32 next_200;
    u32 saved_interrupts_204;
    u32 lock_depth_208;
} AudioManagerStreamShutdownPool;

typedef struct AudioManagerStreamShutdownRecord {
    u32 request_00;
    u8 pad_04[0x5C];
} AudioManagerStreamShutdownRecord;

typedef struct AudioManagerStreamShutdownSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} AudioManagerStreamShutdownSlot;

typedef struct AudioManagerStreamShutdownCounter {
    u8 pad_00[4];
    u32 count_04;
    u8 pad_08[0x20];
} AudioManagerStreamShutdownCounter;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). This function touches the records,
 * the slot pool, the six playback slots and the two counters. The other
 * declarations are matching-only layout reservations, not additional owned
 * state: the configured selector discards this unit's .bss and aliases its
 * section base to the existing audio_stream_right_names allocation. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static AudioManagerStreamShutdownRecord audio_stream_requests[2];
static u8 lbl_80314A00[2][0xC0];
static AudioManagerStreamShutdownPool audio_stream_pool;
static u8 lbl_80314D8C[0x2A4];
static AudioManagerStreamShutdownSlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static u8 sound_tracks[0x314];
static u8 music_request_set_aside[0x28];
static AudioManagerStreamShutdownCounter music_request_pending;
static AudioManagerStreamShutdownCounter music_request_current;

extern s32 sound_initialised;
extern u32 audio_stream_channel_handles[2];
extern u32 music_sequence_handle;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_8026DBD4(u32 handle);
extern void fn_8026FED4(void *handle, u8 first, u8 second, s32 arg3, s32 arg4, s32 arg5);
extern void fn_802717C4(void *handle);
extern void fn_8023A8E0(void *block);
extern void fn_8026DE24(void);

static inline void fn_80217CB0_lock(void)
{
    if (audio_stream_pool.lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void fn_80217CB0_unlock(void)
{
    if (audio_stream_pool.lock_depth_208 != 0) {
        if (--audio_stream_pool.lock_depth_208 == 0) {
            OSRestoreInterrupts(audio_stream_pool.saved_interrupts_204);
        }
    }
}

static inline u32 fn_80217CB0_find(u32 handle)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        if (audio_stream_pool.slots_00[i].used_00 != 0 && handle == audio_stream_pool.slots_00[i].id_04) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

static inline void fn_80217CB0_stop(AudioManagerStreamShutdownStream *stream)
{
    if (stream->used_00 != 0 && stream->stopped_74 == 0) {
        fn_8026FED4(stream->handle_54, 0, stream->second_15, 0, 0, 0);
        stream->stopped_74 = 1;
        fn_802717C4(stream->handle_54);
        if (stream->pending_78 == 0) {
            fn_8023A8E0(stream->file_info_18);
            stream->used_00 = 0;
        } else {
            stream->release_7C = 1;
        }
    }
}

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80217CB0_tables(u32 which)
{
    switch (which) {
    case 0:
        return audio_stream_right_names;
    case 1:
        return lbl_80314900;
    case 2:
        return audio_stream_requests;
    case 3:
        return lbl_80314A00;
    case 4:
        return &audio_stream_pool;
    case 5:
        return lbl_80314D8C;
    case 6:
        return sound_effect_slots;
    case 7:
        return lbl_803150A8;
    case 8:
        return sound_tracks;
    case 9:
        return music_request_set_aside;
    case 10:
        return &music_request_pending;
    default:
        return &music_request_current;
    }
}

typedef struct StreamLookup {
    u32 handle;
    u32 found;
} StreamLookup;

void audio_manager_stream_shutdown(void)
{
    s32 i;
    AudioManagerStreamShutdownSlot *slot;
    AudioManagerStreamShutdownStream *stream;
    s32 j;

    StreamLookup query;

    if (sound_initialised == 0) {
        return;
    }
    if (music_sequence_handle != -1) {
        fn_8026DBD4(music_sequence_handle);
        music_sequence_handle = -1;
    }
    music_request_current.count_04 = 0;
    music_request_pending.count_04 = 0;
    slot = sound_effect_slots;
    for (i = 0; i < 6; i++, slot++) {
        if (slot->handle_00 != -1) {
            fn_8026DBD4(slot->handle_00);
            slot->handle_00 = -1;
        }
        slot->age_08 = 10000;
    }
    for (j = 0; j < 2; j++) {
        query.handle = audio_stream_channel_handles[j];
        if (query.handle != -1) {
            fn_80217CB0_lock();
            query.found = fn_80217CB0_find(query.handle);
            if (query.found != 0xFFFFFFFF) {
                stream = &audio_stream_pool.slots_00[query.found];
                fn_80217CB0_stop(stream);
                if (stream->partner_08 != 0) {
                    fn_80217CB0_stop(stream->partner_08);
                }
                if (stream->partner_0C != 0) {
                    fn_80217CB0_stop(stream->partner_0C);
                }
            }
            fn_80217CB0_unlock();
            audio_stream_channel_handles[j] = -1;
            audio_stream_requests[j].request_00 = 0;
        }
    }
    fn_8026DE24();
}
