typedef signed int s32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x0C];
    s32 title_state_0c;
} ModeStateArray;

extern ModeStateArray main_mode_states;

extern void startup_task_make(void);
extern void task_run_scheduler_pass(void);

/* Mode-3 state 16: create the bootstrap task, run one task-list pass and
 * move to state 17 (title_front_state17_wait_startup), which waits for its result. */
void title_front_state16_make_startup(void) {
    startup_task_make();
    task_run_scheduler_pass();
    main_mode_states.title_state_0c = 0x11;
}
