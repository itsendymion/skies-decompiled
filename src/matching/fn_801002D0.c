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

extern char warp_request_by_name_message[];
extern char warp_name[];
extern RouteWarpMenuState party_route;
extern ModeStateArray main_mode_states;
extern s32 player_footprint_points;

extern void warp_save_player_pose(void);
extern void debug_print_compiled_out(char* message, ...);
extern void script_set_variable15(s32 route_slot);
extern void fn_8025F120(char* dst, char* src);

/* Like warp_request_stage but without the early warp-name parse: stores the name,
   snapshots the route, publishes the selection and sets exit state 15. */
void warp_request_stage_unparsed(char* route_name) {
    s8 route_slot;

    if (route_name == 0) {
        /* "Warp Name Is Illegal!! %s"; the logger is an empty stub. */
        debug_print_compiled_out(warp_request_by_name_message, route_name);
    }

    fn_8025F120(warp_name, route_name);
    warp_save_player_pose();

    if (player_footprint_points == 1 && party_route.route_id_04 == 0x63) {
        route_slot = 0;
    } else {
        route_slot = (s8)(party_route.route_letter_08 - 0x61);
    }

    script_set_variable15((s32)route_slot + (party_route.route_id_04 * 10));
    /* Field runtime state 15: exit (field_mode_leave). */
    main_mode_states.mode6_state_18 = 0xF;
}
