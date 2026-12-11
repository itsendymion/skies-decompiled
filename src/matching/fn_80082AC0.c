typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleBoardFormationFitsActor {
    u8 pad_00[0xAC];
    s8 size_AC;
    u8 pad_AD[0x01];
    s16 flags_AE;
} BattleBoardFormationFitsActor;

extern BattleBoardFormationFitsActor *battle_members[];

s32 battle_board_formation_fits(s8 x, s8 y, u8 *grid, s32 index)
{
    s32 mask;
    s32 size;
    s32 i;
    s32 j;
    s32 raw;
    u8 cell;

    mask = battle_members[index]->flags_AE & 0xC;
    size = battle_members[index]->size_AC;
    switch (mask) {
    case 4:
        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                raw = grid[x + i + (y + j) * 11];
                cell = raw;
                if (raw != index + 0x50) {
                    if (cell >= 0x7C) {
                        return 0;
                    }
                    if (cell >= 0x50 && cell <= 0x7F) {
                        return 0;
                    }
                }
            }
        }
        break;
    case 8:
        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                raw = grid[x + i + (y + j) * 11];
                cell = raw;
                if (raw != index + 0x50) {
                    if (cell == 0 || cell >= 0x7D) {
                        return 0;
                    }
                    if (cell >= 0x50 && cell <= 0x7F) {
                        return 0;
                    }
                }
            }
        }
        break;
    case 0xC:
        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                raw = grid[x + i + (y + j) * 11];
                cell = raw;
                if (raw != index + 0x50) {
                    if (cell >= 0x7D) {
                        return 0;
                    }
                    if (cell >= 0x50 && cell <= 0x7F) {
                        return 0;
                    }
                }
            }
        }
        break;
    }
    return 1;
}
