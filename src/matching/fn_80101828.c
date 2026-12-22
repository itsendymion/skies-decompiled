typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#define NULL ((void *)0)

typedef struct QueryParams {
    s8 enabled;
    s8 include_primary;
    s8 include_secondary;
    s8 separator;
    s8 terminator;
} QueryParams;

typedef struct RuntimeWork {
    s32 type;
    s32 count;
    u8 result;
    u8 pad_09[3];
    u32 primary_resource;
    u32 secondary_resource;
} RuntimeWork;

typedef struct RuntimeState {
    u8 pad_00[0x18];
    u32 state;
    u8 pad_1C[0x10];
} RuntimeState;

typedef struct RouteCompanion {
    u8 pad_00[0x2A];
    u16 route_id;
} RouteCompanion;

typedef struct Route {
    u8 pad_00[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_44[4];
    s32 index;
    u8 pad_4C[0x16C];
    RouteCompanion *companion;
} Route;

typedef struct GlobalFlags {
    u8 pad_00[0x88];
    s32 flags;
    u8 pad_8C[0xCCC];
} GlobalFlags;

extern s32 battle_results_run_and_poll(void);
extern void encounter_transition_restart(void);
s32 encounter_transition_step_cleared(s32);                               /* extern */
extern s32 encounter_scheduler_step(void);
extern s32 board_tiles_pending(void);
extern s32 world_cell_files_ready(void);
extern void field_message_merge_pending(void);
extern void light_area_step(void);
extern void minimap_toggle_on_start(void);
extern void field_queued_sprites_draw(void);
extern void warp_save_player_pose(void);
extern s32 route_warp_menu(void);
extern void field_mode_teardown(void);
extern void field_mode_init(void);
extern void field_mode_leave(void);
u32 stage_handler_find(u32);                               /* extern */
u32 field_data_take_result(s32);                               /* extern */
extern s32 ship_shared_object_finalise_when_ready(void);
extern void ship_route_warp_load(void);
extern void ship_battle_clock_step(void);
extern void ship_route_mode_select_and_update(void);
extern void ship_route_timeline_frame(void);
extern void ship_route_segment_end(void);
extern void ship_route_entries_register(void);
extern void draw_context_reapply_full(void);
s32 rumble_stop_and_clear(s32);                               /* extern */
s32 rumble_apply_packet(s32, s8 *);                         /* extern */
s32 rumble_channel_available(s32);                               /* extern */
extern void scene_light_give_all(void);
void main_mode_enter(s32);                              /* extern */
void arena_free_list0_clone(void *);                           /* extern */
extern void field_script_runtime_tick(void);
extern void field_script_runtime_reset(void);
extern void music_resume_set_aside(void);
extern void music_pause_set_aside(void);
extern void sound_slots_stop_copy(void);
extern void audio_manager_stream_shutdown(void);
extern void sound_effect_play(s32, s32, s32);
extern void music_queue_request(s32, s32, s32);
extern void sound_track_release_until(s32);
extern void sound_bank_load_and_wait(const char *);
extern void task_run_scheduler_pass(void);
extern void task_set_index_limit(u32);
extern void capture_copy_frame(void);
extern void camera_start_transition(void);
extern const char field_sound_bank_path[0x14];
extern s8 field_stage_path[0x100];
extern u8 script_byte_variables[0x120];
extern GlobalFlags event_flag_bits;
extern RuntimeWork party_route;
extern RuntimeState main_mode_states;
extern s32 marker_label_shown;
extern void *field_queued_sprite_groups;
extern void *field_queued_menu_nodes;
extern s32 encounter_rumble_pad;
extern s32 encounter_start_kind;
extern u32 player_model_file_request;
extern s32 stage_file_request;
extern s32 field_after_ship_battle;
extern s32 ship_route_warp_pending;
extern s32 debug_battle_mode;
extern s32 forced_battle_transition;
extern s32 field_menu_allowed;
extern s32 player_control_locked;
extern Route *player_actor;
extern s32 field_left_for_stage;
extern u16 player_resume_route_id;
extern s32 player_resume_heading;
extern f32 player_resume_z;
extern f32 player_resume_y;
extern f32 player_resume_x;
extern s32 active_pad_index;
extern s32 field_after_battle;
extern s32 field_stage_requested;
extern s32 reset_in_progress;

void field_mode_machine(void) {
    QueryParams primary_query;
    QueryParams alternate_query;
    s32 entity_count;
    s32 query_result;
    s32 alternate_query_result;
    s32 cleanup_result;
    s32 final_cleanup_result;
    s32 special_result;
    s32 resources_ready;
    s32 wait_count;
    s32 save_slot;
    s32 query_retries;
    s32 fallback_slot;
    s32 alternate_query_retries;
    s32 cleanup_retries;
    s32 final_cleanup_retries;
    s32 has_route;
    u32 primary_resource;
    u32 secondary_resource;
    u32 next_state;

    special_result = 0;
    if ((s32) reset_in_progress == 1) {
        main_mode_states.state = 0xFU;
    }
    switch (main_mode_states.state) {
    case 0:
        field_mode_init();
        main_mode_states.state = 1U;
        return;
    case 2:
        if (route_warp_menu() == 0) {
            return;
        }
        main_mode_states.state = 3U;
        return;
    case 1:
        if ((s32) field_stage_requested == 0) {
            field_stage_path[0] = 0;
            field_stage_path[1] = 0;
            main_mode_states.state = 2U;
            return;
        }
        field_stage_requested = 0;
        main_mode_states.state = 3U;
        /* Fall through. */
    case 3:
        main_mode_states.state = stage_handler_find(main_mode_states.state);
        return;
    case 4:
        if (battle_results_run_and_poll() == 1) {
            music_resume_set_aside();
            main_mode_states.state = 5U;
            return;
        }
        break;
    case 5:
        resources_ready = 0;
        primary_resource = field_data_take_result(stage_file_request);
        party_route.primary_resource = primary_resource;
        if (primary_resource != 0U) {
            if ((u32) player_model_file_request != 0U) {
                secondary_resource = field_data_take_result(player_model_file_request);
                party_route.secondary_resource = secondary_resource;
                if (secondary_resource == 0U) {
                    resources_ready = 0;
                } else {
                    resources_ready = 1;
                }
            } else {
                resources_ready = 1;
            }
        }
        if (resources_ready == 1) {
            if (board_tiles_pending() == 1) {
                main_mode_states.state = 6U;
                return;
            }
            main_mode_states.state = 7U;
            return;
        }
        break;
    case 6:
        if (world_cell_files_ready() == 1) {
            main_mode_states.state = 7U;
            /* Fall through. */
        case 7:
            task_run_scheduler_pass();
            if ((party_route.type == 0x83) && ((s32)party_route.result == 0x65)) {
                field_script_runtime_reset();
                wait_count = 0;
                do {
                    field_script_runtime_tick();
                    wait_count += 1;
                } while (wait_count < 0xC8);
                special_result = 1;
            }
            ship_route_entries_register();
            task_run_scheduler_pass();
            main_mode_states.state = 8U;
            if (special_result == 0) {
                field_script_runtime_reset();
            }
            player_control_locked = 0;
            field_menu_allowed = 1;
            field_after_battle = 0;
            field_after_ship_battle = 0;
            return;
        }
        break;
    case 8:
        marker_label_shown = 0;
        ship_route_timeline_frame();
        minimap_toggle_on_start();
        camera_start_transition();
        field_script_runtime_tick();
        ship_route_mode_select_and_update();
        field_message_merge_pending();
        draw_context_reapply_full();
        scene_light_give_all();
        task_run_scheduler_pass();
        ship_battle_clock_step();
        field_queued_sprites_draw();
        light_area_step();
        entity_count = encounter_scheduler_step();
        encounter_start_kind = entity_count;
        if (entity_count > 0) {
            capture_copy_frame();
            has_route = 1;
            player_resume_x = player_actor->x;
            player_resume_y = player_actor->y;
            player_resume_z = player_actor->z;
            player_resume_heading = player_actor->index;
            player_resume_route_id = player_actor->companion->route_id;
        } else {
            has_route = 0;
        }
        if ((has_route == 1) && ((s32)main_mode_states.state == 8)) {
            if (field_queued_menu_nodes != NULL) {
                arena_free_list0_clone(field_queued_menu_nodes);
                field_queued_menu_nodes = NULL;
            }
            if (field_queued_sprite_groups != NULL) {
                arena_free_list0_clone(field_queued_sprite_groups);
                field_queued_sprite_groups = NULL;
            }
            sound_slots_stop_copy();
            music_pause_set_aside();
            sound_track_release_until(5);
            sound_track_release_until(6);
            encounter_transition_restart();
            encounter_transition_step_cleared(forced_battle_transition);
            save_slot = -1;
            if ((event_flag_bits.flags & 0x10) && (rumble_channel_available(active_pad_index) == 1)) {
                save_slot = active_pad_index;
            }
            encounter_rumble_pad = save_slot;
            if (save_slot >= 0) {
                primary_query.enabled = 1;
                query_retries = 9;
                primary_query.include_primary = 1;
                primary_query.include_secondary = 1;
                primary_query.separator = 0x2E;
                primary_query.terminator = 0;
retry_primary_query:
                query_result = rumble_apply_packet(encounter_rumble_pad, (s8 *)&primary_query);
                if ((query_result != 0) && (query_result != -2)) {
                    if (query_retries-- != 0) {
                        goto retry_primary_query;
                    }
                }
            }
            main_mode_states.state = 9U;
            return;
        }
        if ((s32) ship_route_warp_pending == 1) {
            ship_route_warp_pending = 0;
            ship_route_warp_load();
            audio_manager_stream_shutdown();
            if (party_route.count < 0x1F4) {
                capture_copy_frame();
                encounter_transition_restart();
                main_mode_states.state = 0xCU;
                encounter_transition_step_cleared(forced_battle_transition);
                fallback_slot = -1;
                if ((event_flag_bits.flags & 0x10) && (rumble_channel_available(active_pad_index) == 1)) {
                    fallback_slot = active_pad_index;
                }
                encounter_rumble_pad = fallback_slot;
                if (fallback_slot >= 0) {
                    alternate_query.enabled = 1;
                    alternate_query_retries = 9;
                    alternate_query.include_primary = 1;
                    alternate_query.include_secondary = 1;
                    alternate_query.separator = 0x2E;
                    alternate_query.terminator = 0;
retry_alternate_query:
                    alternate_query_result = rumble_apply_packet(encounter_rumble_pad, (s8 *)&alternate_query);
                    if ((alternate_query_result != 0) && (alternate_query_result != -2)) {
                        if (alternate_query_retries-- != 0) {
                            goto retry_alternate_query;
                        }
                    }
                }
                next_state = 0xC;
            } else {
                next_state = 0xE;
            }
            main_mode_states.state = next_state;
            return;
        }
        if ((s32)script_byte_variables[0x4C] == 0x4C) {
            main_mode_states.state = 0xFU;
            return;
        }
        break;
    case 12:
        sound_effect_play(-2, 1, 0xE);
        main_mode_states.state = 0xDU;
        /* fallthrough */
    case 13:
        if (encounter_transition_step_cleared(forced_battle_transition) == 1) {
            forced_battle_transition = -1;
            main_mode_states.state = 0xEU;
            return;
        }
        break;
    case 9:
        sound_bank_load_and_wait(field_sound_bank_path);
        sound_effect_play(-2, 1, 0xE);
        field_left_for_stage = 0;
        main_mode_states.state = 0xAU;
        /* fallthrough */
    case 10:
        if (encounter_transition_step_cleared(forced_battle_transition) == 1) {
            if ((s32) encounter_rumble_pad >= 0) {
                cleanup_retries = 9;
retry_cleanup:
                cleanup_result = rumble_stop_and_clear(encounter_rumble_pad);
                if ((cleanup_result != 0) && (cleanup_result != -2)) {
                    if (cleanup_retries-- != 0) {
                        goto retry_cleanup;
                    }
                }
                encounter_rumble_pad = -1;
            }
            forced_battle_transition = -1;
            main_mode_states.state = 0xBU;
            return;
        }
        break;
    case 14:
        if (ship_shared_object_finalise_when_ready() == 1) {
            music_queue_request(0, 4, 0);
            if ((s32) encounter_rumble_pad >= 0) {
                final_cleanup_retries = 9;
retry_final_cleanup:
                final_cleanup_result = rumble_stop_and_clear(encounter_rumble_pad);
                if ((final_cleanup_result != 0) && (final_cleanup_result != -2)) {
                    if (final_cleanup_retries-- != 0) {
                        goto retry_final_cleanup;
                    }
                }
                encounter_rumble_pad = -1;
            }
            main_mode_states.state = 0xFU;
            /* Fall through. */
        case 15:
            field_mode_leave();
            return;
        }
        break;
    case 11:
        if (field_queued_menu_nodes != NULL) {
            arena_free_list0_clone(field_queued_menu_nodes);
            field_queued_menu_nodes = NULL;
        }
        if (field_queued_sprite_groups != NULL) {
            arena_free_list0_clone(field_queued_sprite_groups);
            field_queued_sprite_groups = NULL;
        }
        task_set_index_limit(0x7FFFFFFF);
        warp_save_player_pose();
        field_mode_teardown();
        ship_route_segment_end();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        sound_bank_load_and_wait(field_sound_bank_path);
        player_actor = NULL;
        debug_battle_mode = 0;
        field_stage_requested = 1;
        main_mode_enter(7);
        break;
    }
}
