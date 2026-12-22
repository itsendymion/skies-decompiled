typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleGameOverPromptPad {
    u8 pad_00[0x8];
    u32 held_08;
    u32 pressed_0C;
    u8 pad_10[0x14];
} BattleGameOverPromptPad;

typedef struct BattleGameOverPromptTask {
    u8 pad_00[0x4];
    struct BattleGameOverPromptTask *next_04;
    u8 pad_08[0x10];
    u8 flags_18;
} BattleGameOverPromptTask;

extern s32 game_over_prompt_state;
extern s32 battle_game_over_timer;
extern s32 game_over_choice;
extern f32 battle_game_over_pulse_step;
extern f32 battle_game_over_pulse;
extern f32 fade_level;
extern s32 screen_fading;
extern s32 fade_toward_black;
extern s32 field_stage_requested;
extern s32 lbl_80347704;
extern s32 battle_mode_state;
extern s32 battle_bank_is_boss;
extern s32 boss_music_m0462_layout;
extern s32 active_pad_index;
extern BattleGameOverPromptTask *battle_task;
extern BattleGameOverPromptPad pad_inputs[4];
extern u8 script_byte_variables[];

extern const f32 lbl_80348080;
extern const f32 lbl_80348084;
extern const f32 lbl_80348088;
extern const f32 lbl_8034808C;
extern const f32 lbl_80348098;
extern const f32 lbl_8034809C;
extern const f32 lbl_803480A0;
extern const f32 lbl_803480A4;
extern const f32 lbl_803480A8;
extern const f32 lbl_803480AC;
extern const f32 lbl_803480B0;

extern void battle_frame_run_tasks(void);
extern void fade_queue_overlay_quad(f32 alpha, f32 depth);
extern void sound_bank_load_and_wait(const char *path);
extern void music_queue_request(s32 a, s32 b, s32 c);
extern void text_style_set_colour(s32 color);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void battle_draw_selection_bar(f32 opacity, f32 depth);
extern void fade_restart_with_idle_dimmer(void);
extern void fade_start_to_black(f32 value);
extern void warp_request_stage(const char *script);
extern void main_mode_enter(int value);
extern void fade_set_black_now(void);
extern void battle_gauge_request_shutdown(void);
extern void battle_sprites_release(void);
extern void battle_portrait_release_model(void);
extern void battle_shared_state_release_entries(void);
extern void fade_request_step_flag(void);
extern void task_run_scheduler_pass(void);
extern void arena_free_all_list0_clone(void);
extern void texture_cache_reset_and_free_list(void);
extern void sound_slots_stop(void);
extern void sound_request_stop_by_id(u32 value);
extern s8 field_pick_battle_bank(void);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_stv_random_family_name(char *path);
extern s32 party_is_healthy(void);
extern void music_queue_request_list(s32 first, s32 count, ...);

static inline void return_to_title(void)
{
    BattleGameOverPromptTask *task;

    battle_gauge_request_shutdown();
    battle_sprites_release();
    battle_portrait_release_model();
    battle_shared_state_release_entries();
    fade_request_step_flag();
    task = battle_task;
    if (task != 0) {
        do {
            task->flags_18 |= 0x40;
            task = task->next_04;
        } while (task != 0);
    }
    task_run_scheduler_pass();
    arena_free_all_list0_clone();
    texture_cache_reset_and_free_list();
}

/* Game-over prompt state machine (state game_over_prompt_state). 0/1 dim the screen for
   60 frames, then play /sound/m0367.mlt and enter 2, which draws "Would you
   like to try again?" with the answers "I never give up!" / "I quit.", moves
   the cursor with pad bits 4/8 and blinks it. Confirming picks state 3 (first
   answer: fade, 20: shut down to the title path, 21: reload the area music
   and sound banks, back to 0) or 4 (second answer: fade, 10, 11: run the
   ME090A.sct script). State 100 is the plain shutdown path. */
void battle_game_over_prompt(void)
{
    char path[0x40];
    f32 saved;
    s32 timer;

    switch (game_over_prompt_state) {
    case 0:
        game_over_prompt_state = 1;
        fade_level = lbl_80348080;
        battle_game_over_timer = 60;
        battle_frame_run_tasks();
        fade_queue_overlay_quad(fade_level, lbl_80348084);
        break;
    case 1:
        timer = battle_game_over_timer;
        fade_level = lbl_80348080;
        battle_game_over_timer = timer - 1;
        if (timer > 0) {
            battle_frame_run_tasks();
            fade_queue_overlay_quad(fade_level, lbl_80348084);
            break;
        }
        sound_bank_load_and_wait("/sound/m0367.mlt");
        music_queue_request(0, 3, 0);
        game_over_prompt_state = 2;
        battle_game_over_pulse_step = lbl_80348088;
        game_over_choice = 0;
    case 2:
        fade_level = lbl_80348080;
        text_style_set_colour(-1);
        saved = text_style_get_depth();
        text_style_set_depth(lbl_8034808C);
        text_add_debug_line(0x50, 0x140, "Would you like to try again?");
        text_add_debug_line(0xA0, 0x168, "I never give up!");
        text_add_debug_line(0xA0, 0x180, "I quit.");
        text_style_set_depth(saved);
        if (pad_inputs[active_pad_index].pressed_0C & 4) {
            game_over_choice++;
        }
        if (pad_inputs[active_pad_index].pressed_0C & 8) {
            game_over_choice--;
        }
        game_over_choice &= 1;
        if (pad_inputs[active_pad_index].held_08 & 0x100) {
            game_over_prompt_state = game_over_choice + 3;
            break;
        }
        battle_game_over_pulse += battle_game_over_pulse_step;
        if (0.0f > battle_game_over_pulse_step) {
            if (0.7f > battle_game_over_pulse) {
                battle_game_over_pulse = 0.7f;
                battle_game_over_pulse_step = lbl_803480A0;
            }
        } else if (1.0f < battle_game_over_pulse) {
            battle_game_over_pulse = 1.0f;
            battle_game_over_pulse_step = lbl_80348088;
        }
        battle_frame_run_tasks();
        fade_queue_overlay_quad(fade_level, lbl_803480A8);
        battle_draw_selection_bar(battle_game_over_pulse, lbl_803480AC);
        break;
    case 4:
        if (screen_fading != 1) {
            if (fade_toward_black == 0) {
                fade_restart_with_idle_dimmer();
                fade_start_to_black(lbl_803480B0);
                screen_fading = 1;
            }
            game_over_prompt_state = 10;
        } else {
            battle_frame_run_tasks();
        }
        break;
    case 10:
        if (screen_fading != 1) {
            game_over_prompt_state = 11;
        }
        battle_frame_run_tasks();
        break;
    case 11:
        field_stage_requested = 1;
        script_byte_variables[0x18] = 1;
        warp_request_stage("ME090A.sct");
        main_mode_enter(6);
        lbl_80347704 = 0;
        break;
    case 3:
        if (screen_fading != 1) {
            if (fade_toward_black == 0) {
                fade_restart_with_idle_dimmer();
                fade_start_to_black(lbl_803480B0);
                screen_fading = 1;
            }
            game_over_prompt_state = 20;
        } else {
            battle_frame_run_tasks();
        }
        break;
    case 20:
        if (screen_fading != 1) {
            if (fade_toward_black == 0) {
                fade_set_black_now();
            }
            game_over_prompt_state = 21;
            return_to_title();
        } else {
            battle_frame_run_tasks();
        }
        break;
    case 21:
        battle_mode_state = 0;
        sound_slots_stop();
        sound_request_stop_by_id(1);
        fn_8025CB24(path, "/sound/m04%02d.samp", field_pick_battle_bank());
        sound_bank_load_and_wait(path);
        battle_stv_random_family_name(path);
        sound_bank_load_and_wait(path);
        if (battle_bank_is_boss == 1) {
            if (party_is_healthy() == 1) {
                if (boss_music_m0462_layout == 1) {
                    music_queue_request_list(0, 9, 4, 12, 4, 0, 4, 1, 4, 2, 4, 3, 4, 4, 4, 5, 4, 6, 4, 7);
                } else {
                    music_queue_request_list(0, 5, 4, 9, 4, 0, 4, 1, 4, 2, 4, 3);
                }
            } else if (boss_music_m0462_layout == 1) {
                music_queue_request_list(0, 9, 4, 12, 4, 0, 4, 1, 4, 2, 4, 3, 4, 4, 4, 5, 4, 6, 4, 7);
            } else {
                music_queue_request_list(0, 3, 4, 8, 4, 4, 4, 5);
            }
        } else {
            music_queue_request(0, 4, 0);
        }
        game_over_prompt_state = 0;
        break;
    case 100:
        return_to_title();
        break;
    }
}
