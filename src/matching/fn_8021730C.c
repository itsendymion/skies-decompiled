typedef unsigned int u32;

extern u32 audio_stream_fade_frames;
extern u32 audio_stream_fade_channel;
extern u32 music_request_current[];
extern void sound_handle_fade_volume(u32 object, int value, int mode);

void sound_handle_stop_fading(u32 object, int mode) {
    if (object == 0) {
        return;
    }

    if (object == 0x10 || object == 0x11) {
        audio_stream_fade_frames = 0x20;
        audio_stream_fade_channel = object - 0x10;
    } else {
        sound_handle_fade_volume(object, -127, mode);
        if (object == 1) {
            music_request_current[1] = 0;
        }
    }
}
