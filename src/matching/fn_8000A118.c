typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern s16 battle_music_queue_active;
extern s32 battle_debug_bank_loaded;
extern s32 battle_task;
extern s32 portrait_task;
extern s32 party_gauge_hud_task;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern s32 debug_battle_mode;
extern s32 battle_mode_state;
extern s32 lbl_80347380;
extern s32 screen_fading;
extern f32 fade_level;
extern s32 fade_toward_black;
extern void* task_layer4;
extern s32 reset_in_progress;
extern s32 lbl_80347704;
extern f32 lbl_80348098;
extern f32 lbl_803480B0;
extern char battle_disc_directory;
extern void (*battle_phase_handlers[])(void);

extern void battle_game_over_prompt(void);
extern void battle_task_list_anchor_callback(void*);
extern void battle_teardown(void);
extern void battle_portrait_load_model(void);
extern int battle_state_predicate_true(void);
extern void battle_music_step_queue_advance(void);
extern void battle_two_pass_reset(void);
extern void battle_frame_end(void);
extern void battle_resource_tables_reset(void);
extern void battle_field_state_reset(void);
extern void battle_main_create_task(void);
extern void battle_stage_load_and_init_states(void);
extern void battle_frame_run_tasks(void);
extern void battle_start_reset_subsystems(void);
extern void battle_stv_load_random_bank_sync(void);
extern void battle_field_bootstrap_state_reset(void);
extern int battle_main_always_ready(void);
extern void battle_setup_members_and_formation(void);
extern void battle_board_setup_grid_and_pieces(void);
extern void pad_rows_reset(void);
extern void draw_context_reset_stacks(void);
extern void fade_restart_with_idle_dimmer(void);
extern void fade_start_to_black(f32);
extern void fade_set_black_now(void);
extern void disc_change_directory(char*);
extern void battle_sprites_load(void);
extern void boot_store_three_words(s32, s32, s32);
extern void text_reset_display_state(void);
extern void task_reset_with_layer_task(void);
extern void task_run_scheduler_pass(void);
extern void* task_set_task(void*, void (*)(void*));
extern u32 OSGetTick(void);
extern void game_srand(u32);

/* Battle mode per-frame state machine on battle_mode_state: setup (0-3),
   run (4-5), fade out (6-7), teardown (8); 9, 11 and 12 are side
   paths. */
void battle_mode_state_machine(void) {
    s32 temp;

    if (reset_in_progress == 1) {
        battle_mode_state = 8;
        battle_debug_bank_loaded = 0;
    }

    if (battle_music_queue_active != 0) {
        battle_music_step_queue_advance();
    }

    switch (battle_mode_state) {
    case 0:
        battle_task = 0;
        if (battle_debug_bank_loaded == 0 && debug_battle_mode != 0) {
            battle_debug_bank_loaded = 1;
            battle_stv_load_random_bank_sync();
        }
        boot_store_three_words(0, 0, 0);
        battle_mode_state = 1;
    case 1:
        lbl_80347704 = 1;
        party_gauge_hud_task = 0;
        portrait_task = 0;
        /* Seeds the game RNG. */
        game_srand(OSGetTick());
        game_srand(OSGetTick());
        task_reset_with_layer_task();
        /* Anchor task; battle_teardown flags every task after it. */
        battle_task = (s32)task_set_task(task_layer4, battle_task_list_anchor_callback);
        fade_restart_with_idle_dimmer();
        pad_rows_reset();
        draw_context_reset_stacks();
        battle_resource_tables_reset();
        battle_field_state_reset();
        pad_rows_reset();
        text_reset_display_state();
        task_run_scheduler_pass();
        temp = debug_battle_mode;
        lbl_80347380 = 0;
        if (temp != 0) {
            battle_mode_state = 2;
        } else {
            battle_mode_state = 3;
        }
        break;
    case 2:
        battle_mode_state = 3;
        break;
    case 11:
        if (battle_state_predicate_true() != 0) {
            battle_mode_state = 12;
        }
        break;
    case 12:
        if (battle_main_always_ready() != 0) {
            battle_mode_state = 3;
        }
        break;
    case 3:
        battle_field_bootstrap_state_reset();
        battle_two_pass_reset();
        /* "/battle" */
        disc_change_directory(&battle_disc_directory);
        battle_setup_members_and_formation();
        battle_start_reset_subsystems();
        battle_stage_load_and_init_states();
        battle_board_setup_grid_and_pieces();
        battle_sprites_load();
        battle_portrait_load_model();
        temp = debug_battle_mode;
        current_battle_phase = 0;
        current_battle_phase_step = 0;
        if (temp != 0) {
            battle_stv_load_random_bank_sync();
        }
        battle_main_create_task();
        battle_mode_state = 4;
        break;
    case 4:
        battle_frame_run_tasks();
        break;
    case 5:
        /* Ten-entry phase handler table (battle_phase_init ... battle_phase_side_ran). */
        battle_phase_handlers[current_battle_phase]();
        battle_frame_run_tasks();
        battle_frame_end();
        break;
    case 6:
        if (screen_fading != 1) {
            if (fade_toward_black == 0) {
                fade_restart_with_idle_dimmer();
                /* lbl_803480B0 = 7.5f, lbl_80348098 = 0.0f. */
                fade_start_to_black(lbl_803480B0);
                screen_fading = 1;
                fade_level = lbl_80348098;
            }
            battle_mode_state = 7;
        }
        battle_frame_run_tasks();
        break;
    case 7:
        if (screen_fading != 1) {
            if (fade_toward_black == 0) {
                fade_set_black_now();
            }
            battle_mode_state = 8;
        }
        battle_frame_run_tasks();
        break;
    case 8:
        battle_teardown();
        break;
    case 9:
        battle_game_over_prompt();
        break;
    }
}
