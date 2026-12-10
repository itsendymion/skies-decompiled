extern int play_time_seconds;
extern int play_time_total_seconds;
extern int main_mode;
extern int play_time_counting_paused;

/*
 * Once-per-second alarm handler (installed by play_time_start_alarm): counts total
 * seconds and, in main modes 6/7 while not paused, play-time seconds.
 */
void play_time_alarm(void) {
    play_time_total_seconds++;

    if (main_mode != 6 && main_mode != 7) {
        return;
    }

    if (play_time_counting_paused != 1) {
        play_time_seconds++;
    }
}
