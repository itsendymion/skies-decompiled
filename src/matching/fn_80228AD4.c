typedef signed int s32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x0C];
    s32 title_state_0c;
} ModeStateArray;

extern ModeStateArray main_mode_states;
extern s32 title_startup_result;

extern s32 startup_sequence_result(void);
extern void main_mode_enter(s32 arg0);
extern void task_run_scheduler_pass(void);

/* Mode-3 (title front end) state 17: waits for the bootstrap task's result
 * (-1 = pending). Result 1 goes to the title screen (state 9); any other
 * result switches to main mode 6 via state 18. */
void title_front_state17_wait_startup(void) {
    s32 result = startup_sequence_result();
    title_startup_result = result;

    if (result != -1) {
        if (result == 1) {
            main_mode_states.title_state_0c = 9; /* title screen setup, title_screen_setup */
        } else {
            main_mode_states.title_state_0c = 0x12; /* idle state title_front_state18_empty */
            main_mode_enter(6); /* select main mode 6 */
        }

        task_run_scheduler_pass();
        task_run_scheduler_pass();
    }

    task_run_scheduler_pass();
}
