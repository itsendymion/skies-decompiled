typedef unsigned char u8;

typedef struct FieldModeTeardownState {
    char pad_00[0x0C];
    void *field_0C;
    void *field_10;
} FieldModeTeardownState;

extern FieldModeTeardownState party_route;
extern u8 field_stage_path[];
extern void *field_route_task;
__declspec(section ".sdata") extern u8 uv_manager[];
extern void *field_message_window_task;
extern void *field_queued_menu_nodes;
extern void *field_queued_sprite_groups;

extern void sfx_tasks_stop_all(void);
extern void minimap_clear_dirty_flags(void);
extern void field_menu_release_root_task(void);
extern void chunk_draw_empty_teardown(void);
extern void ship_route_transition_release(void);
extern void fade_request_step_flag(void);
extern void texture_slot_manager_destroy(void *arg0);
extern void task_release(void *arg0);
extern void field_data_teardown(void *arg0);
extern void encounter_files_release(void);
extern void field_script_scene_teardown(void);
extern void draw_context_pop(int arg0);
extern void sound_track_wait_loads(void);
extern void field_data_registry_drain(void);
extern void field_teardown_hook_stub(void);
extern void field_record_table_free(void);
extern void collision_pools_release(void);
extern void model_load_end_background_tasks(void);
extern void texture_cache_release_all_but_capture(void);
extern void arena_free_list0_clone(void *arg0);

/* Field teardown: shuts down the field subsystems in a fixed order, releases
   the stage lookup blocks and frees the two work blocks from field_mode_init. */
void field_mode_teardown(void) {
    sfx_tasks_stop_all();
    minimap_clear_dirty_flags();
    field_menu_release_root_task();
    chunk_draw_empty_teardown();
    ship_route_transition_release();
    fade_request_step_flag();
    texture_slot_manager_destroy(uv_manager);
    task_release(field_route_task);
    field_route_task = 0;

    if (party_route.field_10 != 0) {
        field_data_teardown(party_route.field_10);
        party_route.field_10 = 0;
    }

    /* Unlike +0x10, +0x0C is torn down without a null test. */
    field_data_teardown(party_route.field_0C);
    party_route.field_0C = 0;
    encounter_files_release();

    if ((signed char)field_stage_path[1] != 0) {
        field_script_scene_teardown();
    }

    draw_context_pop(0);
    task_release(field_message_window_task);
    field_message_window_task = 0;
    sound_track_wait_loads();
    field_data_registry_drain();
    field_teardown_hook_stub();
    field_record_table_free();
    collision_pools_release();
    model_load_end_background_tasks();
    texture_cache_release_all_but_capture();

    if (field_queued_menu_nodes != 0) {
        arena_free_list0_clone(field_queued_menu_nodes);
        field_queued_menu_nodes = 0;
    }

    if (field_queued_sprite_groups != 0) {
        arena_free_list0_clone(field_queued_sprite_groups);
        field_queued_sprite_groups = 0;
    }
}
