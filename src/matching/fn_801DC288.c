typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
} RouteWarpMenuState;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 title_state_0c;
} ModeStateArray;

extern RouteWarpMenuState party_route;
extern ModeStateArray main_mode_states;
extern char main_sound_bank_path1[];
extern char main_sound_bank_path2[];
extern u32 main_mode;
extern s32 sound_initialised;
extern s32 field_stage_requested;
extern s32 field_after_battle;
extern s32 main_frame_count;

extern void game_reset_every_system(void);
extern void sound_bank_load_and_wait(char *path);
extern u32 fn_80237328(void);
extern void fn_8026DEB8(s32 output_mode);
extern void controller_choose_active_pad(void);
extern void title_front_run_frame(void);
extern void field_mode_machine(void);
extern void battle_mode_state_machine(void);
extern void script_set_variable15(s32 value);
extern void ending_task_step(void);
extern void file_request_pump_once(void);
extern void sound_manager_update(void);

void main_mode_dispatch(void) {
    switch (main_mode) {
    case 0:
        game_reset_every_system();
        main_mode = 2;
        main_mode_states.field_08 = 0;
        break;
    case 2:
        sound_initialised = 1;
        sound_bank_load_and_wait(main_sound_bank_path1);
        fn_8026DEB8((s32)(fn_80237328() == 1));
        sound_bank_load_and_wait(main_sound_bank_path2);
        if (field_stage_requested == 0) {
            party_route.previous_route_id_00 = 2;
            party_route.route_id_04 = 2;
            party_route.route_letter_08 = 'a';
        }
        main_mode = 3;
        main_mode_states.title_state_0c = 0;
        break;
    case 3:
        controller_choose_active_pad();
        title_front_run_frame();
        break;
    case 6:
        field_mode_machine();
        break;
    case 7:
        battle_mode_state_machine();
        script_set_variable15(10000);
        field_after_battle = 1;
        break;
    case 9:
        ending_task_step();
        break;
    default:
        break;
    }

    file_request_pump_once();
    if (sound_initialised == 1) {
        sound_manager_update();
    }
    main_frame_count++;
}
