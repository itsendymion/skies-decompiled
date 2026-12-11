typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleBoardShipFootprintFitsShip {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
    s16 flags_AE;
} BattleBoardShipFootprintFitsShip;

typedef struct BattleBoardShipFootprintFitsContext {
    s16 index_00;
    u8 pad_02[0x06];
    BattleBoardShipFootprintFitsShip *shape_08;
} BattleBoardShipFootprintFitsContext;

extern BattleBoardShipFootprintFitsShip *battle_members[];
extern u8 *board_grid;

/* Checks whether the context's ship footprint (width x height cells of the 11-wide board grid) can be placed
 * with its top-left corner at (column, row): every cell other than the ship's own marker (0x50 + index) must not
 * hold another ship marker (0x50..0x7F) and must suit the ship's terrain mask (4: below 0x7C; 8: nonzero and
 * below 0x7D; 0xC: below 0x7D). Returns 1 when the whole footprint fits, 0 otherwise. */
s32 battle_board_ship_footprint_fits(BattleBoardShipFootprintFitsContext *context, void *other, s8 column, s8 row)
{
    s16 y;
    s32 raw;
    s32 mask;
    u8 *cell;
    u8 *grid;
    s32 x;
    s32 index;
    s32 key;
    s8 w;
    s16 width;
    s16 height;
    s32 i;
    s32 j;
    u8 value;

    y = row;
    x = column;
    index = context->index_00;
    mask = battle_members[index]->flags_AE & 0xC;
    w = context->shape_08->width_AC;
    width = w;
    height = context->shape_08->height_AD;
    key = index + 0x50;
    grid = board_grid;
    for (i = 0; i < height; i++) {
        cell = grid + (y + i) * 11 + x;
        for (j = 0; j < width; j++) {
            raw = *cell;
            value = raw;
            if (raw != key) {
                if (value >= 0x50 && value <= 0x7F) {
                    return 0;
                }
                switch (mask) {
                case 4:
                    if (value >= 0x7C) {
                        return 0;
                    }
                    break;
                case 8:
                    if (value == 0 || value >= 0x7D) {
                        return 0;
                    }
                    break;
                case 0xC:
                    if (value >= 0x7D) {
                        return 0;
                    }
                    break;
                }
            }
            cell++;
        }
    }
    return 1;
}
