typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipSideStatusBitsSelf {
    char pad_00[0x0E];
    s16 index;
} ShipSideStatusBitsSelf;

extern s32 ship_round_phase;
extern s32 ship_rule_turn;
extern u8 *ship_channel_flags;
extern s8 *ship_lane_table;
extern s32 ship_view_side;

s32 ship_side_status_bits(ShipSideStatusBitsSelf *self, s32 mode) {
    s16 index;
    s32 result = 0;
    const u8 *first;
    s8 *second;
    s32 side;

    index = self->index;
    first = ship_channel_flags + (ship_rule_turn << 4) + (index << 3)
        + (ship_round_phase << 1);
    second = ship_lane_table + index * 0x211A4
        + ship_round_phase * 0x8468 + 0x8454;
    side = ship_view_side;
    if (index != 0) {
        side ^= 1;
    }

    if (side == 0) {
        if (mode == 0 && (first[0] & 2) != 0) result |= 1;
        if (mode == 1 && (first[0] & 1) != 0) result |= 2;
    } else {
        if (mode == 0 && (first[1] & 2) != 0) result |= 1;
        if (mode == 1 && (first[1] & 1) != 0) result |= 2;
    }
    if (side == 0) {
        if (mode == 0 && second[0] != 0) result |= 1;
        if (mode == 1 && second[1] != 0) result |= 2;
    } else {
        if (mode == 0 && second[2] != 0) result |= 1;
        if (mode == 1 && second[3] != 0) result |= 2;
    }
    return result;
}
