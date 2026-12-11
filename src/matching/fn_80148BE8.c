typedef signed int s32;

typedef struct ShipRouteEntriesAllocateEntry {
    s32 count_00;
    s32 pad_04;
    s32 *payload_08;
} ShipRouteEntriesAllocateEntry;

extern s32 ship_pending_route;
extern ShipRouteEntriesAllocateEntry ship_route_table[];
extern char ship_route_entries_error[];
extern char ship_route_entries_error2[];

extern void debug_print_compiled_out(char *format, ...);
extern s32 *arena_allocate_or_move_list0(s32 *payload, s32 size);

void ship_route_entries_allocate(s32 index)
{
    s32 i;

    if (ship_pending_route != index) {
        debug_print_compiled_out(ship_route_entries_error, index);
    }
    ship_route_table[index].payload_08 = arena_allocate_or_move_list0(ship_route_table[index].payload_08, ship_route_table[index].count_00 * 0x58);
    for (i = 0; i < ship_route_table[index].count_00; i++) {
        if (ship_route_table[index].payload_08[i * 0x16] == -1) {
            debug_print_compiled_out(ship_route_entries_error2, index);
        }
    }
    ship_pending_route = -1;
}
