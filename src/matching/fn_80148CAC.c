typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipRouteEntryInitStateData {
    s32 field_000;
    u8 pad_004[0x44];
    s32 field_048;
    u8 pad_04C[0x0C];
    s32 field_058;
    u8 pad_05C[0x44];
    s32 field_0A0;
    u8 pad_0A4[0x0C];
    s32 field_0B0;
    u8 pad_0B4[0x44];
    s32 field_0F8;
    u8 pad_0FC[0x0C];
    s32 field_108;
    u8 pad_10C[0x44];
    s32 field_150;
} ShipRouteEntryInitStateData;

typedef struct ShipRouteEntryInitStateEntry {
    s32 field_000;
    s32 field_004;
    ShipRouteEntryInitStateData *data;
} ShipRouteEntryInitStateEntry;

extern char ship_route_strings[];
extern ShipRouteEntryInitStateEntry ship_route_table[];
extern s32 ship_round_limit;
extern s32 ship_pending_route;
extern s32 ship_route_entry_count;

extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void debug_print_compiled_out(char *format, ...);

void ship_route_entry_init_state(s32 value) {
    char *message = ship_route_strings;

    if (ship_pending_route != -1) {
        debug_print_compiled_out(message + 0x2F4, value);
    }
    if (value < 0 || value >= 0x20) {
        debug_print_compiled_out(message + 0x334, value);
    }

    if (ship_route_table[value].data != 0) {
        debug_print_compiled_out(message + 0x368, value);
    }

    ship_pending_route = value;
    ship_route_table[value].data = arena_allocate_counted_flagged_list0(1, 0x160);
    ship_round_limit = 4;
    ship_route_table[value].field_004 = 0;
    ship_route_table[value].data->field_000 = -1;
    ship_route_table[value].data->field_048 = -1;
    ship_route_table[value].data->field_058 = -1;
    ship_route_table[value].data->field_0A0 = -1;
    ship_route_table[value].data->field_0B0 = -1;
    ship_route_table[value].data->field_0F8 = -1;
    ship_route_table[value].data->field_108 = -1;
    ship_route_table[value].data->field_150 = -1;
    ship_route_entry_count += 1;
}
