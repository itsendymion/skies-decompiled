typedef unsigned int u32;

extern u32 sound_track_loading;

int sound_track_none_loading(void *unused_argument) {
    return (u32)__cntlzw(sound_track_loading) >> 5;
}
