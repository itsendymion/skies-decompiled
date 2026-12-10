typedef signed int s32;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    unsigned char pad_00[0x0C];
    s32 title_state_0c;
} ModeStateArray;

extern ModeStateArray main_mode_states;
extern s32 lbl_80347818;
extern s32 lbl_80347858;
extern void (*lbl_802F91AC[])(void);

extern void memory_card_service_channel(void);

void title_front_run_frame(void) {
    s32 state = main_mode_states.title_state_0c;

    if ((state >= 9) && (state <= 13)) {
        memory_card_service_channel();
    }

    if (lbl_80347858 != main_mode_states.title_state_0c) {
        lbl_80347818 = 0;
    }

    state = main_mode_states.title_state_0c;
    lbl_80347858 = state;
    lbl_802F91AC[state]();
}
