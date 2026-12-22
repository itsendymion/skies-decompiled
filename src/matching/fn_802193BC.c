typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SoundTrackLoadStreamTrack {
    void *table_00;
    void *samples_04;
    u8 pad_08[8];
    s32 state_10;
    char name_14[0x20];
    u32 flags_34;
    u8 pad_38[4];
} SoundTrackLoadStreamTrack;

typedef struct SoundTrackLoadStreamFile {
    u8 pad_00[0x34];
    u32 length_34;
    u8 pad_38[4];
} SoundTrackLoadStreamFile;

typedef struct SoundTrackLoadStreamSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} SoundTrackLoadStreamSlot;

typedef struct SoundTrackLoadStreamCounter {
    u8 pad_00[4];
    s32 count_04;
    u8 pad_08[0x24];
} SoundTrackLoadStreamCounter;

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
static SoundTrackLoadStreamSlot sound_effect_slots[6];
static SoundTrackLoadStreamFile lbl_803150A8;
static SoundTrackLoadStreamFile lbl_803150E4;
static SoundTrackLoadStreamTrack sound_tracks[11];
static u8 lbl_803153B4[0x80];
static u8 music_request_set_aside[0x28];
static u8 music_request_pending[0x28];
static SoundTrackLoadStreamCounter music_request_current;

extern int sound_heap;
extern u32 music_sequence_handle;
extern s32 sound_effect_bank_swap;
extern SoundTrackLoadStreamTrack *sound_track_loading;
__declspec(section ".sdata2") extern const char sound_track_load_stream_format[];
__declspec(section ".sdata2") extern const char sound_track_suffix_a[];
__declspec(section ".sdata2") extern const char sound_track_suffix_b[];

extern s32 sound_track_index_from_name(char *name);
extern s32 sound_bank_complete_load(void);
extern s32 disc_error_message_for_status(void);
extern void disc_error_show_until_recovered(void);
extern void fn_8026DBD4(u32 handle);
extern void arena_free_list0_clone(void *buffer);
extern s32 sound_track_release(s32 mode);
extern char *fn_8025F120(char *dst, const char *src);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern s32 fn_8023A818(char *path, void *file_info);
extern void *heap_allocate_zeroed(int heap_index, u32 size);
extern void *arena_allocate_tracked(u32 size);
extern s32 fn_8023AB88(void *file_info, void *address, u32 length, u32 offset,
                       void (*callback)(void), s32 priority);
extern void sound_track_load_callback_bit0(void);
extern void sound_track_load_callback_bit1(void);
extern void fn_8023D088(void *file_info);
extern void heap_free(int heap_index, void *allocation);

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_802193BC_tables(u32 which)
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
        return &lbl_803150A8;
    }
    if (which == 9) {
        return &lbl_803150E4;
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

static inline s32 compare_names(const char *name, const char *other)
{
    s32 lower;
    s32 a;
    s32 b;

    while (*name != 0) {
        lower = 0;
        if (*other >= 'a' && *other <= 'z') {
            lower = 1;
        }
        a = *other;
        if (lower) {
            a -= 0x20;
        }
        lower = 0;
        if (*name >= 'a' && *name <= 'z') {
            lower = 1;
        }
        b = *name;
        if (lower) {
            b -= 0x20;
        }
        if (b != a) {
            return -1;
        }
        name++;
        other++;
    }
    return 0;
}

void sound_track_load_stream(const char *name, void *buffer)
{
    SoundTrackLoadStreamTrack *track;
    SoundTrackLoadStreamTrack *current;
    void *table;
    SoundTrackLoadStreamFile *info;
    SoundTrackLoadStreamFile *file;
    void *samples;
    u32 size;
    u32 size2;
    s32 kind;
    char *out;
    s32 i;
    s32 result;
    char local[0x40];
    char path_a[0x40];
    char path_b[0x40];

    for (i = 0, out = local; i < 63; i++) {
        if (name[i] == '.' || name[i] == 0) {
            break;
        }
        *out++ = name[i];
    }
    *out = 0;
    kind = sound_track_index_from_name(local);
    if (kind == 3 || (kind == 7 && sound_effect_bank_swap == 2)) {
        sound_effect_bank_swap = 0;
    } else if (kind == 9) {
        sound_effect_bank_swap = 1;
    } else if (kind == 10) {
        sound_effect_bank_swap = 2;
    } else if (kind == 11) {
        kind = 9;
        sound_effect_bank_swap = 2;
    }
    while (sound_bank_complete_load() != 0) {
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
    if (music_request_current.count_04 == 0 && music_sequence_handle != 0xFFFFFFFF) {
        fn_8026DBD4(music_sequence_handle);
        music_sequence_handle = 0xFFFFFFFF;
    }
    track = &sound_tracks[kind];
    if (track->state_10 >= 0) {
        result = compare_names(local, track->name_14);
        if (result == 0) {
            if (buffer != 0) {
                arena_free_list0_clone(buffer);
            }
            return;
        }
        do {
            sound_track_release(1);
        } while (track->state_10 >= 0);
    }
    sound_track_loading = track;
    fn_8025F120(track->name_14, local);
    track->flags_34 = (buffer != 0) ? 2 : 0;
    file = &lbl_803150E4;
    table = 0;
    fn_8025CB24(path_a, sound_track_load_stream_format, local, sound_track_suffix_a);
    if (fn_8023A818(path_a, file) != 0 && file->length_34 != 0) {
        size = (file->length_34 + 0x1F) & ~0x1F;
        table = heap_allocate_zeroed(sound_heap, size);
        if (table != 0 && fn_8023AB88(file, table, size, 0, sound_track_load_callback_bit0, 2) == 0) {
            table = 0;
        }
    }
    track->table_00 = table;
    if (buffer != 0) {
        samples = buffer;
    } else {
        info = &lbl_803150A8;
        samples = 0;
        fn_8025CB24(path_b, sound_track_load_stream_format, local, sound_track_suffix_b);
        if (fn_8023A818(path_b, info) != 0 && info->length_34 != 0) {
            size2 = (info->length_34 + 0x1F) & ~0x1F;
            samples = arena_allocate_tracked(size2);
            if (samples != 0 && fn_8023AB88(info, samples, size2, 0, sound_track_load_callback_bit1, 2) == 0) {
                samples = 0;
            }
        }
    }
    track->samples_04 = samples;
    current = sound_track_loading;
    if (current->state_10 > -2) {
        current->state_10 = -2;
    } else {
        current->state_10--;
    }
    if (track->table_00 == 0 || track->samples_04 == 0) {
        sound_track_loading = 0;
        if (track->table_00 != 0) {
            fn_8023D088(&lbl_803150E4);
            heap_free(sound_heap, track->table_00);
        }
        if (track->samples_04 != 0) {
            fn_8023D088(&lbl_803150A8);
            arena_free_list0_clone(track->samples_04);
        }
    }
}
