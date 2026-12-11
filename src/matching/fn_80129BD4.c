typedef int s32;
typedef float f32;
typedef double f64;

typedef struct ShipClockRouteEntryEntry {
    char pad_0[0x4];
    s32 weight; /* duration of this entry on the clock */
    char pad_8[0x18];
    s32 field_20;
    char pad_24[0x34];
} ShipClockRouteEntryEntry;

typedef struct ShipClockRouteEntryState {
    s32 count;
    s32 total;
    ShipClockRouteEntryEntry *entries;
} ShipClockRouteEntryState;

extern f32 lbl_8034A380;
extern f64 lbl_8034A388;
extern f32 lbl_8034A3A4;
extern f32 ship_battle_previous_clock;
extern ShipClockRouteEntryEntry *ship_route_entry;
extern ShipClockRouteEntryState *ship_selected_route;
extern s32 enemy_ship_id;
extern s32 ship_route_entry_index;
extern f32 ship_battle_clock;

/* Selects the weighted entry for the current clock: wraps the clock at the
   record total, finds the first entry whose cumulative weight exceeds it,
   and publishes its pointer and id. */
void ship_clock_route_entry(void) {
    ShipClockRouteEntryState *state = ship_selected_route;
    s32 count;
    s32 i;
    s32 sum;

    if (ship_battle_clock >= (f32)state->total) {
        ship_battle_clock = lbl_8034A380;
        ship_battle_previous_clock = lbl_8034A3A4;
    }

    sum = 0;
    i = 0;
    count = state->count;
    while (count > 0) {
        sum += state->entries[i].weight;
        if ((f32)sum > ship_battle_clock) {
            ship_route_entry_index = i;
            break;
        }
        i++;
        count--;
    }

    /* With no hit ship_route_entry_index keeps its previous value. */
    ship_route_entry = (ShipClockRouteEntryEntry *)((char *)state->entries + ship_route_entry_index * 0x58);
    enemy_ship_id = ship_route_entry->field_20;
}
