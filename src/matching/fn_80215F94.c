typedef unsigned int u32;
typedef unsigned char u8;

extern u32 audio_stream_fade_frames;
extern u32 audio_stream_channel_handles;
extern u8 audio_stream_requests[];

u32 audio_stream_open_paired(void *arg0, void *arg1, int arg2);

void audio_stream_start_by_handle(u32 state) {
    if (state == 0x10 || state == 0x11) {
        u32 index = state - 0x10;
        u32 *slots = &audio_stream_channel_handles;
        u8 *entry;
        u32 *slot = &slots[index];

        if (*slot == (u32)-1) {
            entry = audio_stream_requests + (index * 0x60);

            if (*(u32 *)entry != 0) {
                *slot = audio_stream_open_paired(entry, entry + 0x30, 0x78);
                audio_stream_fade_frames = 0;
                *(u32 *)entry = 0;
            }
        }
    }
}
