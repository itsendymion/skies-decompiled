typedef int s32;
typedef unsigned char u8;

extern s32 reset_in_progress;
extern s32 battle_results_music_request;
extern u8* battle_results_state;
extern s32 battle_results_run_state;
extern s32 battle_results_done;
extern char battle_results_sprite_path[];

void battle_results_layout(void);
void battle_results_step(void);
void sprite_file_load_by_path(void* dst, void* src);
void sprite_file_release(void* ptr);
s32 music_queue_request(s32 arg0, s32 arg1, s32 arg2);
void music_stop_if_track(s32 arg0);
void sound_request_stop_by_id(s32 arg0);
void arena_free_list0_clone(void* ptr);

/* Per-frame driver of the result screen (battle_results_layout layout, battle_results_step
   state machine) with its HRS_BEND.BIN resource; state battle_results_run_state, block
   battle_results_state. Sets battle_results_done once torn down. */
void battle_results_run_frame(void) {
    /* Global abort flag: skip straight to teardown. */
    if (reset_in_progress == 1) {
        battle_results_run_state = 0xFF;
    }

    switch (battle_results_run_state) {
        case 0:
        case 0xFE:
            battle_results_layout();
            /* Load "/field/HRS_BEND.BIN"; +0x160C marks it loaded. */
            sprite_file_load_by_path(battle_results_state + 0x15F8, battle_results_sprite_path);
            *(s32*)(battle_results_state + 0x160C) = 1;
            battle_results_run_state = 1;
            music_stop_if_track(4);
            /* Queue a one-entry sound request. */
            battle_results_music_request = music_queue_request(0, 1, 0x12);
            break;
        case 1:
            battle_results_step();
            break;
        case 2:
            battle_results_run_state = 0xFF;
            break;
        /* Teardown. Retail reads +0x160C before the null test below. */
        case 0xFF:
            if (*(s32*)(battle_results_state + 0x160C) == 1) {
                sprite_file_release(battle_results_state + 0x15F8);
                *(s32*)(battle_results_state + 0x160C) = 0;
            }
            sound_request_stop_by_id(1);
            if (battle_results_state != 0) {
                arena_free_list0_clone(battle_results_state);
                battle_results_state = 0;
            }
            /* Done flag, returned by battle_results_run_and_poll. */
            battle_results_done = 1;
            break;
        default:
            battle_results_run_state = 0xFF;
            break;
    }
}
