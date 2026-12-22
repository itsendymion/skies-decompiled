typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipResourceSlotsRefreshEntry {
    u32 words_00[6];
} ShipResourceSlotsRefreshEntry;

typedef struct ShipResourceSlotsRefreshOwner {
    u8 pad_00[0x174];
    ShipResourceSlotsRefreshEntry slots_174[4];
    u8 pad_1D4[0x60];
    ShipResourceSlotsRefreshEntry table_234[1];
} ShipResourceSlotsRefreshOwner;

extern s8 *ship_hit_cells;
__declspec(section ".sdata") extern ShipResourceSlotsRefreshOwner *route_owners[];
extern s32 ship_rule_turn;
extern s32 ship_round_counter;
extern s32 ship_view_side;

s32 ship_resource_slots_refresh(void)
{
    s32 a;
    s32 b;
    s32 c;
    s32 k;

    if (ship_hit_cells[0] == 0) {
        return 0;
    }
    a = ship_rule_turn;
    b = ship_round_counter;
    c = ship_view_side;
    if (ship_hit_cells[1] == a && ship_hit_cells[2] == b && ship_hit_cells[3] == c) {
        return 0;
    }
    if (ship_hit_cells[0] != 0) {
        for (k = 0; k < 4; k++) {
            route_owners[1]->slots_174[k] = route_owners[1]->table_234[*(ship_hit_cells + a * 32 + b * 8 + c * 4 + 6 + k)];
        }
    }
    ship_hit_cells[1] = ship_rule_turn;
    ship_hit_cells[2] = ship_round_counter;
    ship_hit_cells[3] = ship_view_side;
    return 1;
}
