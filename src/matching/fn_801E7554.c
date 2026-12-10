typedef signed int s32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x18];
    s32 mode6_state_18;
} ModeStateArray;

extern ModeStateArray main_mode_states;
extern s32 main_mode;

/*
 * Returns 1 while main mode 6 is in its route/warp transition state
 * (main_mode_states[6] == 0xF, written by field_mode_request_leave_flagged).
 */
s32 route_transition_is_active(void) {
    s32 result = 0;

    if (main_mode == 6) {
        if (main_mode_states.mode6_state_18 == 0xF) {
            result = 1;
        }
    }

    return result;
}
