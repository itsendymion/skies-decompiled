extern int play_time_seconds;

/* Sets the play-time seconds counter (restored from a save). */
void play_time_set(int arg0) {
    play_time_seconds = arg0;
}
