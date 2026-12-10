typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 music_request_set_aside[];
extern u32 music_request_current[];
extern u32 music_set_aside_track;
extern u32 music_set_aside_handle;
extern u32 music_track;
extern u32 music_sequence_handle;

extern void words_copy_block(void *destination, const void *source, u32 length);
extern void fn_8026DB9C(void *handle);
extern void fn_8026DCE4(u8 volume, u16 time, u32 sequence_id, u8 mode);

void music_pause_set_aside(void) {
    if (music_sequence_handle != (u32)-1) {
        fn_8026DCE4(0, 500, music_sequence_handle, 2);
        fn_8026DB9C((void *)music_sequence_handle);
        words_copy_block(music_request_set_aside, music_request_current, 0x28);
        music_set_aside_handle = music_sequence_handle;
        music_set_aside_track = music_track;
        music_request_current[1] = 0;
        music_sequence_handle = (u32)-1;
    }
}
