extern char lbl_802D9724[];
extern int lbl_8034782C;

extern void warp_request_stage(void *value);
extern void main_mode_enter(int value);
extern void arena_free_all_list0_clone(void);
extern void disc_error_clear_latch(void);

void title_leave_with_script_9724(void) {
    lbl_8034782C = 1;
    warp_request_stage(lbl_802D9724);
    main_mode_enter(6);
    arena_free_all_list0_clone();
    disc_error_clear_latch();
}
