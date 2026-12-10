extern int music_track;
extern void sound_request_stop_by_id(int enabled);

void music_stop_if_track(int value) {
    if (value == music_track) {
        sound_request_stop_by_id(1);
    }
}
