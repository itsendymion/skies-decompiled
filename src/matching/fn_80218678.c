/* sound_manager_update: per-frame update of the audio stream module.
 *
 *  1. Releases the playlist's sequence handle (music_sequence_handle) once it has stopped playing.
 *  2. With no sequence playing, takes a newly requested playlist (music_request_pending) and starts the next entry of
 *     the active one (music_request_current): loads the track's data if needed, starts the song and sets its level.
 *  3. Releases every idle playback slot whose voice has finished.
 *  4. Runs the stream fade-out countdown (audio_stream_fade_frames): scales the current stream's volume each frame and
 *     stops the stream, with its partners, when the count reaches zero.
 *
 * Compiler GC/1.3.2-skies, -use_lmw_stmw on (the stream module's other accepted units use the same). */

#define DVDClose fn_8023A8E0
#include <dolphin/dvd.h>
#include <dolphin/os.h>

#include "audio_stream_request.h"

typedef struct SoundManagerUpdateStream SoundManagerUpdateStream;

struct SoundManagerUpdateStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    SoundManagerUpdateStream *partner_08;
    SoundManagerUpdateStream *partner_0C;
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

typedef struct SoundManagerUpdatePool {
    SoundManagerUpdateStream slots_00[4];
    u32 next_200;
    BOOL saved_interrupts_204;
    u32 lock_depth_208;
} SoundManagerUpdatePool;

typedef struct SoundManagerUpdateSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} SoundManagerUpdateSlot;

typedef struct SoundManagerUpdateTrack {
    u8 *table_00;
    void *samples_04;
    u32 group_08;
    u32 song_0C;
    s32 state_10;
    char name_14[0x20];
    s32 kind_34;
    u8 level_38;
    u8 pad_39[3];
} SoundManagerUpdateTrack;

typedef struct SoundManagerUpdateEntry {
    s8 track;
    s8 variant;
} SoundManagerUpdateEntry;

typedef struct SoundManagerUpdatePlaylist {
    s32 position_00;
    s32 count_04;
    SoundManagerUpdateEntry entries_08[16];
} SoundManagerUpdatePlaylist;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). The declarations this function does
 * not touch are matching-only layout reservations, not additional owned state:
 * the configured selector discards this unit's .bss and aliases its section
 * base to the existing audio_stream_right_names allocation. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static AudioStreamRequest audio_stream_requests[2];
static u8 lbl_80314A00[2][0xC0];
static SoundManagerUpdatePool audio_stream_pool;
static u8 lbl_80314D8C[0xC4];
static u8 lbl_80314E50[0x1E0];
static SoundManagerUpdateSlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static SoundManagerUpdateTrack sound_tracks[11];
static u8 lbl_803153B4[0x80];
static u8 music_request_set_aside[0x28];
static SoundManagerUpdatePlaylist music_request_pending;
static SoundManagerUpdatePlaylist music_request_current;

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80218678_tables(u32 which)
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
        return sound_tracks;
    }
    if (which == 10) {
        return lbl_803153B4;
    }
    if (which == 11) {
        return music_request_set_aside;
    }
    if (which == 12) {
        return &music_request_pending;
    }
    return &music_request_current;
}

extern s32 audio_stream_fade_channel;
extern s32 audio_stream_fade_frames;
extern u32 audio_stream_channel_handles[2];
extern s32 sound_effect_last_this_frame;
extern s32 music_track;
extern u32 music_sequence_handle;

extern s32 sound_bank_complete_load(void);
extern u32 fn_8026DB6C(u32 handle);
extern void fn_8026DBD4(u32 handle);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void sound_track_load_stream(const char *name, void *buffer);
extern s32 disc_error_message_for_status(void);
extern s32 disc_error_show_until_recovered(void);
extern int fn_8028566C(void *queue);
extern u32 fn_8027BF0C(u16 group_id, u16 song_id, void *song, void *parameters, u8 studio);
extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);
extern void fn_8026FED4(u32 handle, u8 volume, u8 pan, u8 surround, u8 aux_a, u8 aux_b);
extern void fn_802717C4(u32 handle);

static inline void lock_pool(SoundManagerUpdatePool *pool)
{
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(SoundManagerUpdatePool *pool)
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

static inline void set_stream_volume(SoundManagerUpdateStream *stream, u8 volume)
{
    if (stream->used_00 != 0 && stream->stopped_74 == 0) {
        fn_8026FED4(stream->handle_54, volume, stream->second_15, 0, 0, 0);
    }
}

static inline void stop_stream(SoundManagerUpdateStream *stream)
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

/* Set the volume of the stream in this slot and both of its partners. */
static inline void fade_slot(u32 *slot, u8 volume)
{
    u32 found;
    u32 id;

    id = *slot;
    lock_pool(&audio_stream_pool);
    found = find_stream(id);
    if (found != 0xFFFFFFFF) {
        set_stream_volume(&audio_stream_pool.slots_00[found], volume);
        if (audio_stream_pool.slots_00[found].partner_08 != 0) {
            set_stream_volume(audio_stream_pool.slots_00[found].partner_08, volume);
        }
        if (audio_stream_pool.slots_00[found].partner_0C != 0) {
            set_stream_volume(audio_stream_pool.slots_00[found].partner_0C, volume);
        }
    }
    unlock_pool(&audio_stream_pool);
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

static inline void wait_for_loader(void)
{
    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
}

void sound_manager_update(void)
{
    SoundManagerUpdateTrack *track;
    s32 i;
    s32 variant;
    s32 offset;
    u32 handle;
    s32 index;
    SoundManagerUpdateSlot *slot;

    sound_bank_complete_load();
    if (music_sequence_handle != 0xFFFFFFFF && fn_8026DB6C(music_sequence_handle) == 0) {
        fn_8026DBD4(music_sequence_handle);
        music_sequence_handle = 0xFFFFFFFF;
    }
    if (music_sequence_handle == 0xFFFFFFFF) {
        if (music_request_pending.count_04 > 0) {
            words_copy_block(&music_request_current, &music_request_pending, 0x28);
            music_request_pending.count_04 = 0;
        }
        if (music_request_current.count_04 > 0 && music_request_current.position_00 < music_request_current.count_04) {
            music_track = music_request_current.entries_08[music_request_current.position_00].track;
            track = sound_tracks;
            track += music_track;
            if (track->state_10 < 0) {
                if (track->state_10 < -5) {
                    music_request_current.count_04 = 0;
                    return;
                }
                sound_track_load_stream(track->name_14, 0);
                wait_for_loader();
                if (track->state_10 < 0) {
                    return;
                }
            }
            if (track->kind_34 != 3) {
                wait_for_loader();
            }
            if (track->state_10 < 0) {
                return;
            }
            fn_8028566C(lbl_80314E50);
            variant = music_request_current.entries_08[music_request_current.position_00].variant;
            offset = *(u16 *)(track->table_00 + 6 + variant * 2) << 2;
            if (offset < 0x100) {
                music_request_current.count_04 = 0;
                return;
            }
            handle = fn_8027BF0C(track->group_08, track->song_0C + variant, track->table_00 + offset, 0, 0);
            music_sequence_handle = handle;
            if (handle != 0xFFFFFFFF) {
                fn_8026DCE4(track->level_38, 0, handle, 0);
                if (++music_request_current.position_00 >= music_request_current.count_04) {
                    if (music_request_current.count_04 == 1) {
                        music_request_current.position_00 = 0;
                    } else {
                        music_request_current.position_00 = 1;
                    }
                }
            }
        }
    }

    slot = sound_effect_slots;
    for (i = 0; i < 6; i++, slot++) {
        if (slot->state_0C == 0 && slot->handle_00 != 0xFFFFFFFF && fn_8026DB6C(slot->handle_00) == 0) {
            if (slot->handle_00 != music_sequence_handle) {
                fn_8026DBD4(slot->handle_00);
            }
            slot->handle_00 = 0xFFFFFFFF;
            slot->age_08 = 10000;
        }
    }

    sound_effect_last_this_frame = 0;
    if (audio_stream_fade_frames > 0) {
        audio_stream_fade_frames--;
        if (audio_stream_channel_handles[audio_stream_fade_channel] != 0xFFFFFFFF) {
            fade_slot(&audio_stream_channel_handles[audio_stream_fade_channel], audio_stream_fade_frames * 120 / 32);
            if (audio_stream_fade_frames == 0) {
                index = audio_stream_fade_channel;
                stop_slot(&audio_stream_channel_handles[index]);
                audio_stream_requests[index].channels[0].filename = 0;
            }
        }
    }
}
