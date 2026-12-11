typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipCardScoreClashSide {
    char pad_00[0x24];
    s16 strength_24;
} ShipCardScoreClashSide;

typedef struct ShipCardScoreClashRow {
    char pad_00[0x20];
    ShipCardScoreClashSide *left_20;
    ShipCardScoreClashSide *right_24;
    char pad_28[0x01];
    u8 flags_29;
} ShipCardScoreClashRow;

typedef struct ShipCardScoreClashObject {
    char pad_00[0x04];
    s16 kind_04;
} ShipCardScoreClashObject;

extern ShipCardScoreClashRow *ship_battle_table;

extern s32 game_rand(void);

s16 ship_card_score_clash(ShipCardScoreClashObject *object)
{
    ShipCardScoreClashRow *row;
    s32 result;
    s32 left;
    s32 right;
    s16 range;

    switch (object->kind_04) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 0:
    default:
        row = ship_battle_table;
        if (row->flags_29 & 0x8) {
            result = 1;
        } else {
            left = row->left_20->strength_24;
            right = row->right_24->strength_24;
            range = (left + right) / 4 + 1;
            if (left + game_rand() % range >= right + game_rand() % range) {
                result = 1;
            } else {
                result = 2;
            }
        }
        break;
    }
    return result;
}
