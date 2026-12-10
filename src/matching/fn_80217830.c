#define DVDClose fn_8023A8E0
#include <dolphin/dvd.h>
#include <dolphin/os.h>

#include "audio_stream_request.h"

typedef struct AudioStream AudioStream;

struct AudioStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    AudioStream *partner_08;
    AudioStream *partner_0C;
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

typedef struct AudioPool {
    AudioStream slots_00[4];
    u32 next_200;
    BOOL saved_interrupts_204;
    u32 lock_depth_208;
} AudioPool;

typedef struct AudioSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} AudioSlot;

typedef struct AudioCounter {
    u8 pad_00[4];
    u32 count_04;
    u8 pad_08[0x20];
} AudioCounter;

/* The stream module pools these private objects at retail address 0x803148C0. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static AudioStreamRequest audio_stream_requests[2];
static u8 lbl_80314A00[2][0xC0];
static AudioPool audio_stream_pool;
static u8 lbl_80314D8C[0x2A4];
static AudioSlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static u8 sound_tracks[0x314];
static u8 music_request_set_aside[0x28];
static AudioCounter music_request_pending;
static AudioCounter music_request_current;

extern u32 audio_stream_channel_handles[2];
extern u32 music_sequence_handle;

extern void fn_8026DCE4(u8 volume, unsigned short time, u32 sequence_id, u8 mode);
extern void fn_8026FED4(u32 handle, u8 volume, u8 pan, u8 surround, u8 aux_a, u8 aux_b);
extern void fn_802717C4(u32 handle);

static inline void audio_lock(AudioPool *pool) {
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void audio_unlock(AudioPool *pool) {
    if (pool->lock_depth_208 != 0) {
        if (--pool->lock_depth_208 == 0) {
            OSRestoreInterrupts(audio_stream_pool.saved_interrupts_204);
        }
    }
}

static inline u32 audio_find(u32 handle) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (audio_stream_pool.slots_00[i].used_00 != 0 && handle == audio_stream_pool.slots_00[i].id_04) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

static inline void audio_stop(AudioStream *stream) {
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

/* Earlier functions in the retail unit establish this order for the private BSS objects.
 * The function selector discards this layout helper, its switch table and the duplicate BSS. */
#pragma section RX ".text.audio_order"
__declspec(section ".text.audio_order") static void *audio_storage_order(u32 which) {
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

static inline void release_stream(u32 *slot) {
    u32 found;
    u32 id;
    id = *slot;
    audio_lock(&audio_stream_pool);
    found = audio_find(id);
    if (found != 0xFFFFFFFFu) {
        AudioStream *stream = &audio_stream_pool.slots_00[found];
        audio_stop(stream);
        if (audio_stream_pool.slots_00[found].partner_08)
            audio_stop(audio_stream_pool.slots_00[found].partner_08);
        if (audio_stream_pool.slots_00[found].partner_0C)
            audio_stop(audio_stream_pool.slots_00[found].partner_0C);
    }
    audio_unlock(&audio_stream_pool);
    *slot = -1;
}
static inline void clear_channel(u32 handle) {
    u32 index = handle - 0x10;
    release_stream(&audio_stream_channel_handles[index]);
    audio_stream_requests[index].channels[0].filename = 0;
}
static inline void release_channel(u32 handle) {
    u32 channel = handle - 0x10;
    if (audio_stream_channel_handles[channel] != 0xFFFFFFFFu)
        clear_channel(handle);
}
/* Stop the global sequence, one of two stream channels, or a sequence slot. */
void sound_request_stop_by_id(u32 handle) {
    if (handle == 1) {
        if (music_sequence_handle != 0xFFFFFFFFu) {
            fn_8026DCE4(0, 500, music_sequence_handle, 1);
            music_sequence_handle = -1;
        }
        music_request_current.count_04 = 0;
        music_request_pending.count_04 = 0;
    } else if ((handle & 0xfffe) == 0x10) {
        release_channel(handle);
    } else if (handle >= 0x100) {
        AudioSlot *slot;
        u32 id = handle - 0x100;
        int i;
        if (id != music_sequence_handle)
            fn_8026DCE4(0, 100, id, 1);
        slot = sound_effect_slots;
        for (i = 0; i < 6; i++, slot++) {
            if (slot->handle_00 == id) {
                slot->handle_00 = -1;
                slot->age_08 = 10000;
                break;
            }
        }
    }
}
