typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleBoardPlaceShipRandomlyShip {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
    s16 flags_AE;
} BattleBoardPlaceShipRandomlyShip;

typedef struct BattleBoardPlaceShipRandomlySlot {
    u8 pad_00[0x0D];
    s8 x_0D;
    s8 y_0E;
    u8 pad_0F;
} BattleBoardPlaceShipRandomlySlot;

typedef struct BattleBoardPlaceShipRandomlyBoard {
    u8 pad_00[0x0C];
    BattleBoardPlaceShipRandomlySlot slots_0C[8];
} BattleBoardPlaceShipRandomlyBoard;

extern BattleBoardPlaceShipRandomlyShip *battle_members[];
extern BattleBoardPlaceShipRandomlyBoard battle_setup;
extern s8 *board_grid;

extern s32 game_rand(void);

/* Places ship `index` at a random position on the 11-wide board grid: retries random (x, y) in 1..10 until
 * every cell of its width x height footprint suits the ship's flag mask (4: cell 0, 8: cell 0x7C, 0xC: 0 or
 * 0x7C, otherwise 0), then marks the footprint with 0x50 + index and records the position. The retail loops
 * are do-while, and a failing cell only leaves the inner loop. */
void battle_board_place_ship_randomly(s32 index)
{
    s32 mask;
    s8 width;
    s8 height;
    s8 x;
    s8 y;
    s32 i;
    s32 j;
    s32 fits;
    s8 cell;

    mask = battle_members[index]->flags_AE & 0xC;
    width = battle_members[index]->width_AC;
    height = battle_members[index]->height_AD;
    do {
        x = game_rand() % 10 + 1;
        y = game_rand() % 10 + 1;
        fits = 1;
        i = 0;
        do {
            j = 0;
            do {
                if (mask == 4) {
                    if (board_grid[(x + (s8)i) + (y + (s8)j) * 11] != 0) {
                        fits = 0;
                        break;
                    }
                } else if (mask == 8) {
                    if (board_grid[(x + (s8)i) + (y + (s8)j) * 11] != 0x7C) {
                        fits = 0;
                        break;
                    }
                } else if (mask == 0xC) {
                    cell = board_grid[(x + (s8)i) + (y + (s8)j) * 11];
                    if (cell != 0 && cell != 0x7C) {
                        fits = 0;
                        break;
                    }
                } else if (board_grid[(x + (s8)i) + (y + (s8)j) * 11] != 0) {
                    fits = 0;
                    break;
                }
                j++;
            } while ((s8)j < height);
            i++;
        } while ((s8)i < width);
    } while (fits != 1);
    i = 0;
    do {
        j = 0;
        do {
            board_grid[(x + (s8)i) + (y + (s8)j) * 11] = index + 0x50;
            j++;
        } while ((s8)j < height);
        i++;
    } while ((s8)i < width);
    battle_setup.slots_0C[index].x_0D = x;
    battle_setup.slots_0C[index].y_0E = y;
}
