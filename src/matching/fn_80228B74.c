typedef signed int s32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x0C];
    s32 title_state_0c;
} ModeStateArray;

extern u8 title_front_state15_storage_screen_stage_name[];
extern ModeStateArray main_mode_states;

extern void warp_request_stage(void *arg0);
extern void fade_restart_with_idle_dimmer(void);
extern void main_mode_enter(s32 value);
extern void task_run_scheduler_pass(void);
extern void play_time_reset(void);
extern s32 storage_screen_run_frame(void);

void title_front_state15_storage_screen(void)
{
    switch (storage_screen_run_frame()) {
    case 0:
        play_time_reset();
        warp_request_stage(title_front_state15_storage_screen_stage_name);
        main_mode_enter(6);
        break;
    case 1:
        fade_restart_with_idle_dimmer();
        main_mode_states.title_state_0c = 2;
        break;
    case 2:
        break;
    }

    task_run_scheduler_pass();
}
