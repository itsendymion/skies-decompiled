typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleBoardPlaceAllPiecesShip {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
    s16 flags_AE;
} BattleBoardPlaceAllPiecesShip;

typedef struct BattleBoardPlaceAllPiecesStart {
    u8 used_00;
    s8 x_01;
    s8 y_02;
} BattleBoardPlaceAllPiecesStart;

typedef struct BattleBoardPlaceAllPiecesStartTable {
    u8 pad_00[2];
    BattleBoardPlaceAllPiecesStart starts_02[12];
} BattleBoardPlaceAllPiecesStartTable;

typedef struct BattleBoardPlaceAllPiecesPlacement {
    u8 pad_00;
    s8 x_01;
    s8 y_02;
    u8 pad_03;
    f32 x_04;
    f32 y_08;
    s32 field_0C;
} BattleBoardPlaceAllPiecesPlacement;

typedef struct BattleBoardPlaceAllPiecesBoard {
    u8 pad_00[0x18];
    BattleBoardPlaceAllPiecesPlacement slots_18[12];
} BattleBoardPlaceAllPiecesBoard;

extern BattleBoardPlaceAllPiecesBoard battle_setup;
extern BattleBoardPlaceAllPiecesShip *battle_members[];
extern BattleBoardPlaceAllPiecesStartTable *battle_formation;
extern s8 *board_grid;
extern s32 battle_initiative;

extern u32 game_rand(void);
extern void battle_board_build_collision_grid(void);
extern s32 battle_slot_is_able(s8 index);

void battle_board_place_all_pieces(void)
{
    s8 y;
    s32 a;
    s32 b;
    s32 ok;
    s8 cell;
    s32 i;
    s32 attempts;
    BattleBoardPlaceAllPiecesStart *start;
    s16 mask;
    s8 x;
    s8 width;
    s8 height;

restart:
    attempts = 0;
    i = 0;
    do {
        if (battle_members[i] == 0) {
            continue;
        }
        start = &battle_formation->starts_02[i];
        if (start->used_00 == 0xFF) {
            continue;
        }
        if (start->x_01 == -1) {
            if (i < 4) {
                width = 1;
                height = 1;
                for (;;) {
                    x = (s32)game_rand() % 10 + 1;
                    y = (s32)game_rand() % 5 + 6;
                    if (*(board_grid + y * 11 + x) == 0) {
                        break;
                    }
                }
            } else {
                mask = battle_members[i]->flags_AE & 0xC;
                width = battle_members[i]->width_AC;
                height = battle_members[i]->height_AD;
                for (;;) {
                    x = (s32)game_rand() % 10 + 1;
                    y = (s32)game_rand() % 5 + 1;
                    ok = 1;
                    a = 0;
                    do {
                        b = 0;
                        do {
                            if (mask == 4 || mask == 0) {
                                if (board_grid[(x + (s8)a) + (y + (s8)b) * 11] != 0) {
                                    ok = 0;
                                    break;
                                }
                            } else if (mask == 8) {
                                if (board_grid[(x + (s8)a) + (y + (s8)b) * 11] != 0x7C) {
                                    ok = 0;
                                    break;
                                }
                            } else if (mask == 0xC) {
                                cell = board_grid[(x + (s8)a) + (y + (s8)b) * 11];
                                if (cell != 0 && cell != 0x7C) {
                                    ok = 0;
                                    break;
                                }
                            }
                            b++;
                        } while ((s8)b < height);
                        a++;
                    } while ((s8)a < width);
                    if (ok == 1) {
                        break;
                    }
                    attempts++;
                    if (attempts > 50) {
                        battle_board_build_collision_grid();
                        for (i = 0; i < 12; i++) {
                            battle_formation->starts_02[i].x_01 = -1;
                        }
                        goto restart;
                    }
                }
            }
            start->x_01 = x;
            start->y_02 = y;
        } else {
            x = start->x_01;
            y = start->y_02;
            width = battle_members[i]->width_AC;
            height = battle_members[i]->height_AD;
        }
        a = 0;
        do {
            b = 0;
            do {
                board_grid[(x + (s8)a) + (y + (s8)b) * 11] = i + 0x50;
                b++;
            } while ((s8)b < height);
            a++;
        } while ((s8)a < width);
        battle_setup.slots_18[i].x_01 = x;
        battle_setup.slots_18[i].y_02 = y;
    } while (++i < 12);

    switch (battle_initiative) {
    case 0:
        for (i = 0; i <= 11; i++) {
            if (battle_slot_is_able(i)) {
                battle_setup.slots_18[i].field_0C = 0;
            }
        }
        break;
    case 2:
        for (i = 0; i <= 11; i++) {
            if (battle_slot_is_able(i)) {
                battle_setup.slots_18[i].field_0C = 0x8000;
            }
        }
        break;
    default:
        for (i = 0; i <= 3; i++) {
            if (battle_slot_is_able(i)) {
                battle_setup.slots_18[i].field_0C = 0x8000;
            }
        }
        for (i = 4; i <= 11; i++) {
            if (battle_slot_is_able(i)) {
                battle_setup.slots_18[i].field_0C = 0;
            }
        }
        break;
    }
}
