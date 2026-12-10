extern int play_time_counting_paused;

/* Pauses play-time counting (field menu open). */
void play_time_pause(void) {
    play_time_counting_paused = 1;
}
