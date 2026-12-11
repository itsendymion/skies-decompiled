typedef signed int s32;

typedef struct TitleState1ChooseScreensState {
    char pad_00[0x0C];
    s32 field_0C;
} TitleState1ChooseScreensState;

extern TitleState1ChooseScreensState main_mode_states;
extern s32 lbl_8034781C;
extern s32 lbl_8034782C;
extern s32 lbl_80347830;

extern void memory_card_unmount_both(void);
extern void render_flags_clear_extra(void);
extern s32 font_is_loaded(void);

/* Mode-3 state 1: after an ending go to the boot screens (2); if not ready
 * go to 2; after a script launched by state 7/8 go to the title screen (9);
 * otherwise alternate between the script states 7 and 8. */
void title_state1_choose_screens(void) {
    TitleState1ChooseScreensState* state;
    s32 zero;
    s32 value;

    render_flags_clear_extra();

    if (lbl_80347830 != 0) { /* set by the ending task ending_task_step */
        state = &main_mode_states;
        zero = 0;
        lbl_80347830 = zero;
        state->field_0C = 2;
        lbl_8034781C = zero;
        return;
    }

    if (font_is_loaded() == 0) { /* font_loader_state < 3 */
        state = &main_mode_states;
        state->field_0C = 2;
        return;
    }

    if (lbl_8034782C != 0) { /* a state-7/8 script has run */
        state = &main_mode_states;
        zero = 0;
        lbl_8034782C = zero;
        state->field_0C = 9;
        render_flags_clear_extra();
        return;
    }

    memory_card_unmount_both();
    value = lbl_8034781C;
    state = &main_mode_states;
    state->field_0C = (value & 1) + 7; /* 7: ME299A.SCT, 8: ME297A.SCT */
    lbl_8034781C = value + 1;
}
