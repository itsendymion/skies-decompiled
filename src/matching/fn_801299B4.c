typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct ShipBattleClockStepEntry {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
} ShipBattleClockStepEntry;

extern u8 party_route[];
extern f64 lbl_8034A388;
extern f32 lbl_8034A380;
extern f32 ship_battle_previous_clock;
extern s32 ship_party_menu_active;
extern s32 ship_party_menu_handle;
extern s32 ship_round_counter;
extern s32 ship_turn_counter;
extern f32 ship_battle_clock_rate;
extern f32 ship_battle_clock;
extern s32 ship_rounds_per_turn;
extern ShipBattleClockStepEntry *ship_route_entry;

extern void ship_route_refresh_frame(void);
extern void ship_clock_update_callback_empty(void);

static inline s32 route_active(s32 route_id) {
    return route_id >= 0x1F4;
}

void ship_battle_clock_step(void) {
    s32 sum;
    s32 count;
    s32 active;
    ShipBattleClockStepEntry *entry;
    f32 current;

    active = route_active(*(s32 *)(party_route + 4));
    if (active == 0) {
        return;
    }

    ship_battle_previous_clock = ship_battle_clock;
    if (ship_party_menu_handle == 1) {
        ship_party_menu_active = 0;
    }

    ship_battle_clock += ship_battle_clock_rate;
    ship_route_refresh_frame();

    current = ship_battle_clock;
    entry = ship_route_entry;
    sum = entry->field_8 + entry->field_4;
    if (current >= (f32)sum) {
        if (ship_battle_previous_clock != current) {
            ship_clock_update_callback_empty();
            count = ship_round_counter + 1;
            ship_round_counter = count;
            if (count % ship_rounds_per_turn == 0) {
                ship_battle_clock_rate = lbl_8034A380;
                ship_turn_counter++;
            }
        }
    }
}
