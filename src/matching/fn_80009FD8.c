typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleTeardownNode {
    u8 pad0[0x4];
    struct BattleTeardownNode* next;
    u8 pad8[0x10];
    u8 flags;
} BattleTeardownNode;

typedef struct BattleTeardownState {
    u8 pad0[0x18];
    u8 flag;
} BattleTeardownState;

extern BattleTeardownNode* battle_task;
extern s32 game_over_prompt_state;
extern u32 battle_win_music;
extern s16 battle_exit_route;
extern s32 debug_battle_mode;
extern s32 battle_mode_state;
extern s32 field_stage_requested;
extern s32 lbl_80347704;
extern BattleTeardownState script_byte_variables;
extern char battle_teardown_stage_name[];

extern void battle_gauge_request_shutdown(void);
extern void battle_sprites_release(void);
extern void battle_portrait_release_model(void);
extern void battle_shared_state_release_entries(void);
extern void fade_request_step_flag(void);
extern void task_run_scheduler_pass(void);
extern void arena_free_all_list0_clone(void);
extern void main_mode_enter(s32);
extern void texture_cache_reset_and_free_list(void);
extern void sound_request_stop_by_id(u32);
extern void warp_request_stage(char*);

/* Battle teardown (state 8 of battle_mode_state_machine): shuts down HUD tasks and
   subsystems, flags every task after the anchor, resets the battle
   state and routes the exit by the outcome in battle_exit_route. */
void battle_teardown(void) {
    BattleTeardownNode* node;

    battle_gauge_request_shutdown();
    battle_sprites_release();
    battle_portrait_release_model();
    battle_shared_state_release_entries();
    fade_request_step_flag();

    if ((node = battle_task) != 0) {
        do {
            /* Task flag 0x40, also set by the scheduler's release path. */
            node->flags |= 0x40;
            node = node->next;
        } while (node != 0);
    }

    task_run_scheduler_pass();
    battle_mode_state = 0;

    if (debug_battle_mode != 0) {
        arena_free_all_list0_clone();
        main_mode_enter(7);
        texture_cache_reset_and_free_list();
        if (battle_win_music != 0xFFFF) {
            sound_request_stop_by_id(battle_win_music);
        }
        return;
    }

    switch (battle_exit_route) {
    case 2:
        field_stage_requested = 1;
        script_byte_variables.flag = 1;
        /* "ME090A.sct" */
        warp_request_stage(battle_teardown_stage_name);
        main_mode_enter(6);
        lbl_80347704 = 0;
        break;
    case 0:
        arena_free_all_list0_clone();
        main_mode_enter(6);
        lbl_80347704 = 0;
        script_byte_variables.flag = 0;
        break;
    case 1:
        game_over_prompt_state = 0;
        break;
    case 3:
    case 4:
        arena_free_all_list0_clone();
        main_mode_enter(6);
        script_byte_variables.flag = 1;
        lbl_80347704 = 0;
        break;
    }
}
