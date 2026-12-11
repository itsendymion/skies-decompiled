typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipRouteCommitSelectionEntry {
    u8 data[0xC];
} ShipRouteCommitSelectionEntry;

extern s32 ship_route_pending;
extern ShipRouteCommitSelectionEntry ship_route_table[];
extern ShipRouteCommitSelectionEntry *ship_selected_route;
extern s32 ship_rule_turn;
extern s32 ship_round_counter;
extern s32 ship_rounds_elapsed;
extern u8 script_byte_variables[];

extern s32 ship_weighted_state_boundary_test(void);
extern void ship_weighted_clock_reset(void);
extern void ship_clock_route_entry(void);
extern void ship_lane_building(void);

void ship_route_commit_selection(void) {
    if (ship_route_pending != -1 && ship_weighted_state_boundary_test() != 0) {
        ship_rule_turn = ship_route_pending;
        ship_selected_route = &ship_route_table[ship_route_pending];
        ship_weighted_clock_reset();
        ship_rounds_elapsed += ship_round_counter;
        ship_round_counter = 0;
        script_byte_variables[0x101] = 0;
        script_byte_variables[0x100] = 0;
        ship_clock_route_entry();
        ship_route_pending = -1;
        ship_lane_building();
    }
}
