extern char title_leave_with_script_9730_stage_name[];
extern int title_leaving;

extern void warp_request_stage(void *value);
extern void main_mode_enter(int value);
extern void render_flags_set_extra(int value);
extern void arena_free_all_list0_clone(void);
extern void disc_error_clear_latch(void);

void title_leave_with_script_9730(void) {
    title_leaving = 1;
    warp_request_stage(title_leave_with_script_9730_stage_name);
    main_mode_enter(6);
    render_flags_set_extra(0x5000);
    arena_free_all_list0_clone();
    disc_error_clear_latch();
}
