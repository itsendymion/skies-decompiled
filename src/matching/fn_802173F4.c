typedef signed char s8;
typedef signed short s16;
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
    u32 sound_04;
    u32 timeout_08;
    u32 pad_0c;
    u8 volume_10;
    u8 pad_11[3];
} SubsystemEntry;

extern u32 music_track;
extern u32 music_sequence_handle;
extern SoundEntry sound_tracks[];
extern SubsystemEntry sound_effect_slots[6];

extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);

void sound_handle_fade_volume(u32 object, s8 value, s16 mode)
{
    int index;
    int normalized = ((int)value + 0x80) / 2;
    u8 should_timeout = value <= -127;

    if (mode > 500) {
        mode = 500;
    }

    if (object == 1) {
        u8 volume = (u8)((normalized * sound_tracks[music_track].level_38) / 0x80);
        fn_8026DCE4(volume, mode, music_sequence_handle, should_timeout);
    } else if (object >= 0x100) {
        for (index = 0; index < 6; index++) {
            if (object - 0x100 == sound_effect_slots[index].handle_00) {
                if (sound_effect_slots[index].handle_00 != music_sequence_handle) {
                    u8 volume = (u8)((normalized * sound_tracks[sound_effect_slots[index].sound_04].level_38) / 0x80);
                    sound_effect_slots[index].volume_10 = volume;
                    fn_8026DCE4(sound_effect_slots[index].volume_10, mode, object - 0x100, should_timeout);
                }

                if (should_timeout == 1) {
                    sound_effect_slots[index].timeout_08 = 10000;
                }
                break;
            }
        }
    }
}
