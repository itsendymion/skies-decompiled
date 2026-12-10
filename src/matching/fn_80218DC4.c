extern int music_track;
extern int music_sequence_handle;

/* Return the protected stream handle music_sequence_handle while sound table entry 2 is the
 * current one (music_track), otherwise -1. */
int music_field_song_handle(void) {
    int result = -1;

    if (music_track == 2) {
        result = music_sequence_handle;
    }

    return result;
}
