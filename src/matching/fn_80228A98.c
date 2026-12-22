typedef signed int s32;

extern s32 title_front_last_state;
extern s32 lbl_80347818;
extern s32 title_boot_screen_count;
extern s32 title_leaving;

extern void render_flags_clear_extra(void);

void title_front_reset_state_words(void) {
    title_front_last_state = -1;
    lbl_80347818 = 0;
    title_boot_screen_count = 0;
    title_leaving = 0;
    render_flags_clear_extra();
}
