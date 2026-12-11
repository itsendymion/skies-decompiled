typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SoundTrackReleaseTrack {
    void *table_00;
    u8 pad_04[0x0C];
    s32 state_10;
    u8 pad_14[0x28];
} SoundTrackReleaseTrack;

typedef struct SoundTrackReleaseSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} SoundTrackReleaseSlot;

typedef struct SoundTrackReleaseCounter {
    u8 pad_00[4];
    u32 count_04;
    u8 pad_08[0x24];
} SoundTrackReleaseCounter;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects). This function touches the six
 * playback slots, the track table and the request counter; the other objects
 * only fix the retail layout. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static u8 audio_stream_requests[2][0x60];
static u8 lbl_80314A00[2][0xC0];
static u8 audio_stream_pool[0x20C];
static u8 lbl_80314D8C[0xC4];
static u8 lbl_80314E50[0x1E0];
static SoundTrackReleaseSlot sound_effect_slots[6];
static u8 lbl_803150A8[0x78];
static SoundTrackReleaseTrack sound_tracks[11];
static u8 lbl_803153B4[0x80];
static u8 music_request_set_aside[0x28];
static u8 music_request_pending[0x28];
static SoundTrackReleaseCounter music_request_current;

extern int sound_heap;
extern s32 music_set_aside_track;
extern u32 music_set_aside_handle;
extern s32 music_track;
extern u32 music_sequence_handle;
extern s32 sound_track_loaded_count;

extern void fn_8026DBD4(u32 handle);
extern void fn_8027BA84(void);
extern void heap_free(int heap_index, void *allocation);

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_80219834_tables(u32 which)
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
        return music_request_pending;
    }
    return &music_request_current;
}

s32 sound_track_release(s32 mode)
{
    SoundTrackReleaseTrack *track;
    SoundTrackReleaseSlot *slot;
    s32 id;
    s32 i;
    s32 j;

    i = 0;
    track = sound_tracks;
    id = --sound_track_loaded_count;
    for (i = 0; i < 11; i++, track++) {
        if (track->state_10 == id) {
            if (music_sequence_handle != -1 && music_track == i) {
                if (mode == 0) {
                    sound_track_loaded_count++;
                    return -1;
                }
                fn_8026DBD4(music_sequence_handle);
                music_sequence_handle = -1;
                music_request_current.count_04 = 0;
            }
            if (music_set_aside_handle != -1 && music_set_aside_track == i) {
                if (mode == 0) {
                    sound_track_loaded_count++;
                    return -1;
                }
                fn_8026DBD4(music_set_aside_handle);
                music_set_aside_handle = -1;
            }
            slot = sound_effect_slots;
            for (j = 0; j < 6; j++, slot++) {
                if (slot->index_04 == i) {
                    if (slot->handle_00 != music_sequence_handle) {
                        fn_8026DBD4(slot->handle_00);
                    }
                    slot->handle_00 = -1;
                    slot->age_08 = 10000;
                }
            }
            fn_8027BA84();
            heap_free(sound_heap, track->table_00);
            track->state_10 = -1;
            return i;
        }
    }
    return -1;
}
