typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern void *field_queued_menu_nodes;
extern void *field_queued_sprite_groups;
extern s32 field_leave_to_title;
extern s32 player_actor;
extern s32 field_left_for_stage;
extern f32 player_resume_x;
extern s32 field_stage_requested;
extern s32 reset_in_progress;

extern s8 script_byte_variables[];
extern u8 party_route[];
extern u8 warp_name[];
__declspec(section ".sdata2") extern f32 lbl_80349B00;

extern void warp_head_name_parse(void *arg0, void *arg1);
extern void field_mode_teardown(void);
extern void ship_route_segment_end(void);
extern void main_mode_enter(s32 arg0);
extern void arena_free_list0_clone(void *arg0);
extern void arena_free_all_list1(void);
extern void task_run_scheduler_pass(void);
extern void task_set_index_limit(u32 arg0);

/* Field exit (runtime state 15): frees the work blocks, runs the teardown,
   clears the player, parses the warp name and selects the next mode
   (9, 6 or 3). */
void field_mode_leave(void) {
    if (field_queued_menu_nodes != 0) {
        arena_free_list0_clone(field_queued_menu_nodes);
        field_queued_menu_nodes = 0;
    }

    if (field_queued_sprite_groups != 0) {
        arena_free_list0_clone(field_queued_sprite_groups);
        field_queued_sprite_groups = 0;
    }

    task_set_index_limit(0x7FFFFFFF);
    field_left_for_stage = 1;
    field_mode_teardown();
    ship_route_segment_end();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    player_actor = 0;
    arena_free_all_list1();

    /* 0x4C ('L') marker byte: skips the warp-name parse and selects mode 9. */
    if (script_byte_variables[0x4C] != 0x4C) {
        field_stage_requested = 1;
        /* FLT_MAX. */
        player_resume_x = lbl_80349B00;

        if (reset_in_progress != 1 && field_leave_to_title != 1) {
            warp_head_name_parse(party_route, warp_name);
        }
    }

    if (script_byte_variables[0x4C] == 0x4C) {
        script_byte_variables[0x4C] = 0;
        main_mode_enter(9);
    } else if (field_leave_to_title == 0) {
        main_mode_enter(6);
    } else {
        main_mode_enter(3);
    }
}
