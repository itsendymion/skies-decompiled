typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry {
    u32 handle_00;
    u8 pad_04[0x34];
    u8 level_38;
} SoundEntry;

typedef struct SubsystemEntry {
    u32 handle_00;
    u8 pad_04[0x0C];
    u8 level_10;
} SubsystemEntry;

typedef struct SubsystemCursor {
    int index;
    SubsystemEntry *entry;
} SubsystemCursor;

extern u32 music_track;
extern u32 music_sequence_handle;
extern SoundEntry sound_tracks[];
extern SubsystemEntry sound_effect_slots[6];

extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);

void sound_sequences_apply_levels(void)
{
    SubsystemCursor cursor;

    if (music_sequence_handle != (u32)-1) {
        u8 volume = (u8)((127 * sound_tracks[music_track].level_38) /
                         0x80);
        fn_8026DCE4(volume, 500, music_sequence_handle, 0);
    }

    cursor.index = 0;
    cursor.entry = sound_effect_slots;
    for (; cursor.index < 6; cursor.index++, cursor.entry++) {
        if (cursor.entry->handle_00 != (u32)-1) {
            u8 volume = (u8)((127 * cursor.entry->level_10) / 0x80);
            fn_8026DCE4(volume, 500, cursor.entry->handle_00, 0);
        }
    }
}
