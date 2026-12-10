typedef unsigned int u32;
typedef unsigned char u8;

extern u32 audio_stream_current_handle;
extern u32 audio_stream_fade_frames;
extern u32 audio_stream_channel_handles;
extern u8 audio_stream_requests[];

u32 audio_stream_open_paired(void *arg0, void *arg1, int arg2);

/* Start the loaded stream slot named by audio_stream_current_handle (0x10/0x11): open its two
 * channel records as a stereo pair and record the play id. */
void audio_stream_start_request(void) {
    u32 state = audio_stream_current_handle;

    if (state == 0x10 || state == 0x11) {
        u32 index = state - 0x10;
        u32 *slots = &audio_stream_channel_handles;
        u8 *entry;
        u32 *slot = &slots[index];

        /* Only when the slot is not already playing. */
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
