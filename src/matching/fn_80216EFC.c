extern void sound_request_stop_by_id(unsigned int handle);

extern void *sound_effect_play(int, int, int);

/* Stop a sound handle through sound_request_stop_by_id. */
void sound_handle_stop(unsigned int handle) {
    sound_request_stop_by_id(handle);
}

void *sound_effect_play_kind15(int arg0, int arg1) {
    return sound_effect_play(0xF, arg0, arg1);
}
