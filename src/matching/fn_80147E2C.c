typedef signed char s8;
typedef signed int s32;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    s8 route_letter_08;
} RouteWarpMenuState;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    unsigned char pad_00[0x18];
    s32 mode6_state_18;
} ModeStateArray;

extern RouteWarpMenuState party_route;
extern ModeStateArray main_mode_states;
extern char ship_route_strings[];
extern char ship_route_warp_name[];
extern s32 ship_route_warp_pending;

extern void warp_save_player_pose(void);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void warp_request_stage_unparsed(char *route_name);

void ship_route_warp_start(char *route_name) {
    warp_save_player_pose();
    fn_8025CB24(ship_route_warp_name, ship_route_strings,
                party_route.route_id_04,
                party_route.route_letter_08);
    warp_request_stage_unparsed(route_name);
    ship_route_warp_pending = 1;
    main_mode_states.mode6_state_18 = 0xC;
}
