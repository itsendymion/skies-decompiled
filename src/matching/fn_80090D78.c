extern int battle_results_done;
extern void battle_results_run_frame(void);

int battle_results_run_and_poll(void) {
    battle_results_run_frame();
    return battle_results_done;
}
