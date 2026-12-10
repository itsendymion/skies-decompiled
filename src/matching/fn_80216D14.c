typedef unsigned int u32;

extern u32 audio_stream_current_handle;
extern u32 audio_stream_fade_channel;
extern u32 audio_stream_fade_frames;
extern unsigned char music_request_current[];

void sound_handle_fade_volume(u32 arg0, int arg1, void *arg2);

/* Stop the current stream request audio_stream_current_handle: a loaded-but-unstarted slot
 * (0x10/0x11) is flagged for release, any other handle is faded out over
 * `duration`; the handle is then cleared. */
void audio_stream_stop_request(void *arg0) {
    u32 state = audio_stream_current_handle;

    if (state != 0) {
        /* audio_stream_request returns slot + 0x10 for a loaded, not yet started stream. */
        if (state == 0x10 || state == 0x11) {
            audio_stream_fade_frames = 0x20;
            audio_stream_fade_channel = state - 0x10;
        } else {
            /* Value -127 fades out; arg0 is the duration. */
            sound_handle_fade_volume(state, -0x7f, arg0);
            if (state == 1) {
                *(u32 *)(music_request_current + 4) = 0;
            }
        }
    }

    audio_stream_current_handle = 0;
}
