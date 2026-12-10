typedef signed char s8;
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

extern u32 music_track;
extern u32 music_sequence_handle;
extern SoundEntry sound_tracks[];
extern SubsystemEntry sound_effect_slots[6];

extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);

void sound_sequences_scale_master(s8 value)
{
    int normalized = ((int)value + 0x80) / 2;
    int index;

    if (music_sequence_handle != (u32)-1) {
        u8 volume = (u8)((normalized * sound_tracks[music_track].level_38) / 0x80);
        fn_8026DCE4(volume, 500, music_sequence_handle, 0);
    }

    for (index = 0; index < 6; index++) {
        SubsystemEntry *entry = &sound_effect_slots[index];
        if (entry->handle_00 != (u32)-1) {
            u8 volume = (u8)((normalized * entry->level_10) / 0x80);
            fn_8026DCE4(volume, 500, entry->handle_00, 0);
        }
    }
}
