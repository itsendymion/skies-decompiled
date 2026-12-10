typedef signed int s32;

extern s32 lbl_80347858;
extern s32 lbl_80347818;
extern s32 lbl_8034781C;
extern s32 lbl_8034782C;

extern void render_flags_clear_extra(void);

void title_front_reset_state_words(void) {
    lbl_80347858 = -1;
    lbl_80347818 = 0;
    lbl_8034781C = 0;
    lbl_8034782C = 0;
    render_flags_clear_extra();
}
