typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern s32 field_queued_sprite_group_count;
extern void *field_queued_sprite_groups;
extern s32 field_queued_menu_node_count;
extern void *field_queued_menu_nodes;
extern s32 field_after_ship_battle;
extern s32 ship_route_warp_pending;
extern s32 player_ship_placed;
extern s32 player_footprint_points;
extern void *manship_records;
extern char *field_directory;
extern s32 deferred_callback;
extern s32 field_route_task;
extern s32 field_after_battle;

extern char field_draw_context[];
extern char field_persistent_state[];
extern char event_flag_bits[];
extern char party_route[];
__declspec(section ".sdata2") extern char field_directory_path[];
extern f32 lbl_80349B24;
extern f32 lbl_80349B28;

extern void *arena_allocate_tracked(s32 size);
extern s32 stage_is_open_sky(void);
extern void arena_free_all_list0(void);
extern void task_reset_scheduler(void);
extern void model_load_reset_task_table(void);
extern void texture_cache_release_all_but_capture(void);
extern void camera_reset_module(void);
extern void draw_context_init_mode1(void *arg0);
extern void draw_context_push(void *arg0);
extern void fade_layer_reset(void);
extern void clip_planes_set(f32 arg0, f32 arg1);
extern void capture_find_or_setup_texture(s32 arg0);
extern void capture_reload_texture(void);
extern void encounter_transition_set_render_state(void);
extern void text_reset_display_state(void);
extern void actor_draw_init_float_records(void);
extern void field_data_table_reset(void);
extern void battle_reset_id_counter(void);
extern void positional_sfx_list_reset(void);
extern void frame_callbacks_clear_and_hook(void);

/* Field initialisation (runtime state 0): allocates the 0xF00/0x1B8 work
   blocks, initialises the field subsystems and resets the field globals. */
void field_mode_init(void) {
    field_queued_menu_node_count = 0;
    field_queued_sprite_group_count = 0;
    field_queued_menu_nodes = arena_allocate_tracked(0xF00);
    field_queued_sprite_groups = arena_allocate_tracked(0x1B8);
    player_footprint_points = stage_is_open_sky();
    /* "/field/". */
    field_directory = field_directory_path;
    arena_free_all_list0();
    task_reset_scheduler();
    model_load_reset_task_table();
    texture_cache_release_all_but_capture();
    camera_reset_module();
    draw_context_init_mode1(field_draw_context);
    draw_context_push(field_draw_context);
    fade_layer_reset();
    clip_planes_set(lbl_80349B24, lbl_80349B28);

    if (field_after_battle != 1 && field_after_ship_battle != 1) {
        capture_find_or_setup_texture(0);
    } else {
        capture_reload_texture();
    }

    /* Drop any pending deferred callback (deferred_callback_register). */
    deferred_callback = 0;
    encounter_transition_set_render_state();
    text_reset_display_state();
    actor_draw_init_float_records();
    field_data_table_reset();
    battle_reset_id_counter();
    positional_sfx_list_reset();
    frame_callbacks_clear_and_hook();

    field_route_task = 0;
    *(u32 *)(party_route + 0x10) = 0;
    *(u32 *)(party_route + 0x0C) = 0;
    *(u32 *)(event_flag_bits + 0x88) &= 0xFFFEFFFF;
    player_ship_placed = 0;
    ship_route_warp_pending = 0;
    manship_records = field_persistent_state + 0xA0;
}
