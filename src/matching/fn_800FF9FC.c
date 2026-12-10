typedef int s32;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    s32 pad_00[6];
    s32 mode6_state_18;
} ModeStateArray;

extern ModeStateArray main_mode_states;
extern s32 field_leave_to_title;

void field_mode_request_leave_flagged(void) {
    main_mode_states.mode6_state_18 = 0xF;
    field_leave_to_title = 1;
}
