typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct ShipRouteTimelineFrameInner {
    u8 pad_000[0x17A];
    u16 id_17A;
} ShipRouteTimelineFrameInner;

typedef struct ShipRouteTimelineFrameOuter {
    u8 pad_00[0x24];
    ShipRouteTimelineFrameInner *inner_24;
} ShipRouteTimelineFrameOuter;

typedef struct ShipRouteTimelineFrameEntry {
    ShipRouteTimelineFrameOuter *outer_00;
    s32 field_04;
    s32 count_08;
    s32 total_0C;
    s32 index_10;
} ShipRouteTimelineFrameEntry;

typedef struct ShipRouteTimelineFrameRow {
    u8 pad_00[4];
    s32 duration_04;
    s32 start_08;
    u8 pad_0C[0x14];
    s32 id_20;
    u8 pad_24[0x34];
} ShipRouteTimelineFrameRow;

typedef struct ShipRouteTimelineFrameSlot {
    u8 pad_00[0x18];
    s32 flag_18;
    u8 pad_1C[0xF0];
} ShipRouteTimelineFrameSlot;

typedef struct ShipRouteTimelineFrameRoute {
    s32 count_00;
    s32 length_04;
    ShipRouteTimelineFrameRow *rows_08;
} ShipRouteTimelineFrameRoute;

extern char ship_search_error[];
extern ShipRouteTimelineFrameEntry ship_crew_entries[];
extern u8 script_byte_variables[];
extern u8 party_route[];
extern s32 ship_route_timeline_idle;
extern f32 ship_battle_previous_clock;
extern s32 ship_round_running;
extern s32 ship_party_menu_handle;
extern s32 ship_crew_entry_count;
extern ShipRouteTimelineFrameRow *ship_route_entry;
extern ShipRouteTimelineFrameRoute *ship_selected_route;
extern s32 enemy_ship_id;
extern s32 party_ship_id;
extern s32 ship_route_entry_index;
extern s32 ship_round_counter;
extern s32 ship_rounds_per_turn;
extern s32 ship_turn_counter;
extern f32 ship_battle_clock_rate;
extern f32 ship_battle_clock;
extern s32 ship_route_finished;
extern s32 field_menu_allowed;
extern s32 player_control_locked;
extern const f32 lbl_8034A398;
extern const f32 lbl_8034A3A4;

extern void debug_print_compiled_out(char *format, ...);
extern void ship_route_commit_selection(void);
extern void ship_battle_end_round(void);
extern void ship_owner_update_frame(s32 flag);
extern u8 *ship_party_record(void);
extern ShipRouteTimelineFrameSlot *ship_side_records(void);
extern void ship_command_entry_menu(void);
extern void ship_state_store_float_as_int(void);

static inline ShipRouteTimelineFrameEntry *search_ship(s32 id)
{
    ShipRouteTimelineFrameEntry *found;
    s32 i;

    if (id == 0xFFFF) {
        id = party_ship_id;
    }
    found = 0;
    for (i = 0; i < ship_crew_entry_count; i++) {
        if (id == ship_crew_entries[i].outer_00->inner_24->id_17A) {
            found = &ship_crew_entries[i];
        }
    }
    if (found == 0) {
        debug_print_compiled_out(ship_search_error, id);
    }
    return found;
}

static inline void select_row(ShipRouteTimelineFrameRoute *route)
{
    s32 i;
    s32 sum = 0;

    for (i = 0; i < route->count_00; i++) {
        sum += route->rows_08[i].duration_04;
        if ((f32)sum > ship_battle_clock) {
            ship_route_entry_index = i;
            break;
        }
    }
}

void ship_route_timeline_frame(void)
{
    u32 ready;
    ShipRouteTimelineFrameRoute *route;
    ShipRouteTimelineFrameRow *row;
    s32 mode;
    s32 flag;
    ShipRouteTimelineFrameEntry *first;
    ShipRouteTimelineFrameEntry *second;
    u8 *status;
    s8 ratio;
    s8 ratio2;
    ShipRouteTimelineFrameSlot *slots;

    ready = *(s32 *)(party_route + 4) >= 500;
    if (ready == 0) {
        return;
    }
    player_control_locked = 1;
    route = ship_selected_route;
    field_menu_allowed = 0;
    if (ship_battle_clock >= (f32)route->length_04) {
        ship_battle_clock = 0.0f;
        ship_battle_previous_clock = lbl_8034A3A4;
    }
    select_row(route);
    row = &route->rows_08[ship_route_entry_index];
    ship_route_entry = row;
    enemy_ship_id = row->id_20;
    ship_route_commit_selection();
    if (0.0f == ship_battle_clock) {
        if (ship_round_counter % ship_rounds_per_turn == 0) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else if (ship_selected_route != 0 && ship_battle_clock == (f32)ship_route_entry->start_08) {
        if (ship_round_counter % ship_rounds_per_turn == 0) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    if (mode != 0) {
        flag = 0;
        if (mode == 2) {
            script_byte_variables[0x101] = 0;
            flag = 1;
            ship_battle_clock_rate = 0.0f;
            if (ship_route_timeline_idle == 0) {
                ship_battle_end_round();
                ship_round_running = 0;
            }
        } else {
            script_byte_variables[0x101] = 1;
        }
        ship_owner_update_frame(flag);
        ship_route_timeline_idle = 1;
        ship_route_finished = 1;
    } else {
        if (ship_battle_clock == (f32)(ship_route_entry->start_08 + ship_route_entry->duration_04) - lbl_8034A398) {
            script_byte_variables[0x101] = 3;
        } else {
            script_byte_variables[0x101] = 2;
        }
        ship_route_timeline_idle = 0;
    }
    if (0.0f == ship_battle_clock_rate) {
        script_byte_variables[0x100] = 0;
    } else {
        script_byte_variables[0x100] = 1;
    }
    first = search_ship(party_ship_id);
    status = ship_party_record();
    ratio = first->count_08 * 100 / first->total_0C;
    if (ratio == 0 && (first->count_08 != 0 || *(s32 *)(status + 0x250) != 0)) {
        ratio = 1;
    }
    script_byte_variables[0x105] = ratio;
    second = search_ship(enemy_ship_id);
    slots = ship_side_records();
    ratio2 = second->count_08 * 100 / second->total_0C;
    if (ratio2 == 0 && (second->count_08 != 0 || slots[second->index_10].flag_18 != 0)) {
        ratio2 = 1;
    }
    script_byte_variables[0x106] = ratio2;
    if (ship_turn_counter > 100) {
        script_byte_variables[0x107] = 100;
    } else {
        script_byte_variables[0x107] = ship_turn_counter;
    }
    script_byte_variables[0x108] = ship_round_counter % ship_rounds_per_turn;
    ship_command_entry_menu();
    if (ship_party_menu_handle == 1) {
        script_byte_variables[0x102] = 1;
    } else {
        script_byte_variables[0x102] = 0;
    }
    ship_state_store_float_as_int();
}
