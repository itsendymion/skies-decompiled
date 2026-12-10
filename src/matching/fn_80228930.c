extern int play_time_counting_paused;

/* Resumes play-time counting (clears the pause flag). */
void play_time_resume(void) {
    play_time_counting_paused = 0;
}
