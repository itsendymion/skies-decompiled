typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEffectPlayTrack {
    u8 *table_00;
    u8 pad_04[4];
    u32 group_08;
    u32 song_0C;
    s32 state_10;
    u8 request_14[0x20];
    s32 kind_34;
    u8 level_38;
    u8 pad_39[3];
} SoundEffectPlayTrack;

typedef struct SoundEffectPlaySlot {
    u8 *handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} SoundEffectPlaySlot;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). This function touches the request
 * queue, the six playback slots and the track table; the other objects only
 * fix the retail layout. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static u8 audio_stream_requests[2][0x60];
static u8 lbl_80314A00[2][0xC0];
static u8 audio_stream_pool[0x20C];
static u8 lbl_80314D8C[0xC4];
static u8 lbl_80314E50[0x1E0];
static SoundEffectPlaySlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static SoundEffectPlayTrack sound_tracks[11];

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80217FF4_tables(u32 which)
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
        return audio_stream_pool;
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
    return sound_tracks;
}

extern s32 sound_effect_last_this_frame;
extern u8 *music_sequence_handle;
extern s32 sound_effect_bank_swap;

extern void sound_track_load_stream(u8 *request, s32 mode);
extern s32 disc_error_message_for_status(void);
extern void disc_error_show_until_recovered(void);
extern s32 sound_bank_complete_load(void);
extern void fn_8028566C(u8 *queue);
extern void fn_8026DBD4(u8 *handle);
extern u8 *fn_8027BF0C(u16 group, u16 song, u8 *entry, s32 first, s32 second);
extern void fn_8026DCE4(u8 volume, s32 time, u8 *handle, s32 mode);

u8 *sound_effect_play(s32 priority, s8 index, s8 variant)
{
    SoundEffectPlayTrack *track;
    SoundEffectPlaySlot *selected;
    SoundEffectPlaySlot *slot;
    s32 offset;
    s32 best;
    s32 i;
    u8 *handle;

    if (index < 0 || variant < 0) {
        return 0;
    }
    switch (sound_effect_bank_swap) {
    case 1:
        if (index == 3) {
            index = 9;
        }
        break;
    case 2:
        if (index == 3) {
            index = 9;
        } else if (index == 7) {
            index = 10;
        }
        break;
    }
    if (sound_effect_last_this_frame == index + (variant << 4)) {
        return 0;
    }
    sound_effect_last_this_frame = index + (variant << 4);
    track = sound_tracks;
    track += index;
    if (track->state_10 < 0) {
        if (track->state_10 < -5) {
            return 0;
        }
        sound_track_load_stream(track->request_14, 0);
        while (sound_bank_complete_load() != 0) {
            if (disc_error_message_for_status() != -1) {
                disc_error_show_until_recovered();
            }
        }
        if (track->state_10 < 0) {
            return 0;
        }
    }
    if (track->kind_34 != 3) {
        while (sound_bank_complete_load() != 0) {
            if (disc_error_message_for_status() != -1) {
                disc_error_show_until_recovered();
            }
        }
    }
    if (track->state_10 < 0) {
        return 0;
    }
    fn_8028566C(lbl_80314E50);
    offset = *(u16 *)(track->table_00 + 6 + variant * 2) << 2;
    if (offset < 0x100) {
        return 0;
    }
    best = -10000;
    slot = sound_effect_slots;
    for (i = 0; i < 6; i++, slot++) {
        if (best < ++slot->age_08) {
            best = slot->age_08;
            selected = slot;
        }
    }
    if (selected->handle_00 != (u8 *)-1 && selected->handle_00 != music_sequence_handle) {
        fn_8026DBD4(selected->handle_00);
    }
    selected->state_0C = 0;
    handle = fn_8027BF0C(track->group_08, track->song_0C + variant, track->table_00 + offset, 0, 0);
    selected->handle_00 = handle;
    if (handle == (u8 *)-1) {
        return 0;
    }
    selected->volume_10 = track->level_38;
    fn_8026DCE4(selected->volume_10, 0, selected->handle_00, 0);
    selected->index_04 = index;
    selected->age_08 = (priority <= 0) ? 0 : 5000 - priority * 100;
    return selected->handle_00 + 0x100;
}
