typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipRouteSelectionBeginEntry {
    u8 pad_00[8];
    u8 *data;
} ShipRouteSelectionBeginEntry;

extern ShipRouteSelectionBeginEntry ship_route_table[];
extern s32 ship_route_pending;
extern ShipRouteSelectionBeginEntry *ship_selected_route;
extern s32 ship_rule_turn;
extern s32 ship_round_counter;
extern s32 ship_rounds_elapsed;
extern u8 script_byte_variables[];
extern char ship_route_selection_message[];

extern void ship_association_reapply(s32 value);
extern void debug_print_compiled_out(char *format, ...);
extern void ship_weighted_clock_reset(void);
extern void ship_clock_route_entry(void);
extern void ship_lane_building(void);

void ship_route_selection_begin(s32 value) {
    ship_association_reapply(value);
    if (ship_route_table[value].data == 0) {
        debug_print_compiled_out(ship_route_selection_message, value);
    }

    ship_route_pending = value;
    if (ship_selected_route == 0) {
        ship_rule_turn = value;
        ship_selected_route = &ship_route_table[value];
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
