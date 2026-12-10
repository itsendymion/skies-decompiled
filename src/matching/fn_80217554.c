typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry {
    u8 pad_00[0x38];
    u8 level_38;
    u8 pad_39[3];
} SoundEntry;

extern u8 audio_stream_right_names[];
extern u32 music_set_aside_track;
extern u32 music_set_aside_handle;
extern u32 music_track;
extern u32 music_sequence_handle;

extern void words_copy_block(void *destination, const void *source, u32 length);
extern void fn_8026DBD4(void *value);
extern void fn_8026DC54(void *value);
extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);

void music_resume_set_aside(void)
{
    u8 *base = audio_stream_right_names;

    if (music_sequence_handle != (u32)-1) {
        if (music_set_aside_handle != (u32)-1) {
            fn_8026DBD4((void *)music_set_aside_handle);
            music_set_aside_handle = (u32)-1;
        }
    } else if (music_set_aside_handle != (u32)-1) {
        int sequence_id;
        SoundEntry *entry;
        int index;

        fn_8026DC54((void *)music_set_aside_handle);
        words_copy_block(base + 0xBC4, base + 0xB74, 0x28);
        entry = (SoundEntry *)(base + 0x860);
        index = music_set_aside_track;
        entry += index;
        sequence_id = music_set_aside_handle;
        music_track = index;
        music_sequence_handle = sequence_id;
        fn_8026DCE4(entry->level_38, 500, sequence_id, 0);
        music_set_aside_handle = (u32)-1;
    }
}
