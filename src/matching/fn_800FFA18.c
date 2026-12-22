typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} RouteWarpMenuState;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x18];
    s32 mode6_state_18;
} ModeStateArray;

extern char default_stage_name[];
extern char warp_request_by_name_message[];
extern char warp_name[];
extern RouteWarpMenuState party_route;
extern ModeStateArray main_mode_states;
extern s32 field_leave_to_title;
extern s32 player_footprint_points;
extern s32 default_warp_reset_request;
extern float player_resume_x;
extern s32 field_stage_requested;
extern s32 reset_in_progress;
extern float lbl_80349B00;

extern void warp_save_player_pose(void);
extern void warp_head_name_parse(RouteWarpMenuState* entry, char* text);
extern void debug_print_compiled_out(char* message, ...);
extern void script_set_variable15(s32 route_slot);
extern void fn_8025F120(char* dst, char* src);

void warp_request_default_stage(u8* unused) {
    s8 route_slot;
    s32 mode;

    default_warp_reset_request = 1;
    if (default_stage_name == 0) {
        debug_print_compiled_out(warp_request_by_name_message, default_stage_name);
    }

    fn_8025F120(warp_name, default_stage_name);
    warp_save_player_pose();

    if (player_footprint_points == 1 && party_route.route_id_04 == 0x63) {
        route_slot = 0;
    } else {
        route_slot = (s8)(party_route.route_letter_08 - 0x61);
    }

    script_set_variable15((s32)route_slot + (party_route.route_id_04 * 10));

    mode = reset_in_progress;
    player_resume_x = lbl_80349B00;
    main_mode_states.mode6_state_18 = 0xF;
    field_stage_requested = 1;

    if (mode != 1 && field_leave_to_title != 1) {
        warp_head_name_parse(&party_route, warp_name);
    }

    main_mode_states.mode6_state_18 = 0xF;
}
