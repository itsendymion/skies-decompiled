typedef unsigned short u16;

typedef struct ShipRouteModeSelectAndUpdateInner {
    unsigned char pad[0x17A];
    u16 field_17A;
} ShipRouteModeSelectAndUpdateInner;

typedef struct ShipRouteModeSelectAndUpdateOuter {
    unsigned char pad[0x24];
    ShipRouteModeSelectAndUpdateInner *field_24;
} ShipRouteModeSelectAndUpdateOuter;

typedef struct ShipRouteModeSelectAndUpdateEntry {
    ShipRouteModeSelectAndUpdateOuter *field_0;
    unsigned char pad[0x10];
} ShipRouteModeSelectAndUpdateEntry;

extern char ship_search_error[];
extern ShipRouteModeSelectAndUpdateEntry ship_crew_entries[];
extern int ship_crew_entry_count;
extern int party_ship_id;

extern void debug_print_compiled_out(char *format, ...);

static inline ShipRouteModeSelectAndUpdateEntry *find_entry(int id, ShipRouteModeSelectAndUpdateEntry *entry, int count) {
    ShipRouteModeSelectAndUpdateEntry *found = 0;

    while (count > 0) {
        if (id == entry->field_0->field_24->field_17A) {
            found = entry;
        }
        entry++;
        count--;
    }

    return found;
}

static inline ShipRouteModeSelectAndUpdateEntry *lookup_entry(int id) {
    ShipRouteModeSelectAndUpdateEntry *found;

    if (id == 0xFFFF) {
        id = party_ship_id;
    }

    found = find_entry(id, ship_crew_entries, ship_crew_entry_count);

    if (found == 0) {
        debug_print_compiled_out(ship_search_error, id); /* "Search Ship Error %d" */
    }

    return found;
}

typedef signed char s8;
typedef struct RouteConfig {
    unsigned char unknown[0x20];
    int id_20;
} RouteConfig;
extern unsigned char party_route[];
extern s8 script_byte_variables[];
extern int ship_route_mode;
extern RouteConfig *ship_route_entry;
extern ShipRouteModeSelectAndUpdateOuter *player_task;
extern ShipRouteModeSelectAndUpdateInner *player_actor;
extern int ship_orders_pending, ship_party_menu_active, ship_round_running;
extern void ship_subsystem_update_two_stages(void);
extern void ship_cut_in_update_dispatch(void);
extern void ship_owners_reset_work_blocks(void);
static inline int route_active(int route_id) {
    return route_id >= 500;
}
/* Route update while the route id >= 500: on a mode change selects the
   ship entry for the current weighted entry's id (sets the focused object
   and actor), handles the pending reset, then runs the two route updates. */
void ship_route_mode_select_and_update(void) {
    int active = route_active(*(int *)(party_route + 4));
    int mode;
    if (active == 0)
        return;
    mode = script_byte_variables[0x10B];
    if (mode != ship_route_mode) {
        int id;
        ShipRouteModeSelectAndUpdateEntry *found;
        ship_route_mode = mode;
        if (mode == 0)
            id = 0;
        else
            id = ship_route_entry->id_20;
        found = lookup_entry(id);
        /* Retail dereferences a null result after the (no-op) error print. */
        player_task = found->field_0;
        player_actor = found->field_0->field_24;
    }
    if (ship_orders_pending == 1 && ship_party_menu_active == 0) {
        ship_subsystem_update_two_stages();
        ship_orders_pending = 0;
        ship_round_running = 1;
    }
    ship_cut_in_update_dispatch();
    ship_owners_reset_work_blocks();
}
