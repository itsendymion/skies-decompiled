extern void sound_track_load_stream(void* arg0, int arg1);

/* Start loading the named stream track (sound_track_load_stream) without a caller buffer. */
void sound_track_start_loading(void* arg0) {
    sound_track_load_stream(arg0, 0);
}
