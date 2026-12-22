typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleActiveByteValueNormalisedData {
    u8 pad_00[0x5A];
    s16 value_5A;
} BattleActiveByteValueNormalisedData;

typedef struct BattleActiveByteValueNormalisedRoot {
    u8 pad_00[0x24];
    BattleActiveByteValueNormalisedData *data_24;
} BattleActiveByteValueNormalisedRoot;

typedef struct BattleActiveByteValueNormalisedFallback {
    u8 pad_00[0xB6];
    s16 value_B6;
} BattleActiveByteValueNormalisedFallback;

extern BattleActiveByteValueNormalisedRoot *battle_debug_root;
extern BattleActiveByteValueNormalisedFallback *battle_members[];

s8 battle_active_byte_value_normalised(s8 index) {
    s8 value;

    if (battle_debug_root == 0) {
    value = battle_members[index]->value_B6;
    if (value < 0 || value >= 0x10) {
        if (value >= 0x10 && value < 0x20) {
            value = value - 0x10;
        } else if (value >= 0x20 && value < 0x30) {
            value = value - 0x20;
        } else if (value >= 0x30 && value < 0x3A) {
            value = value - 0x30;
        } else if (value >= 0x3A && value < 0x40) {
            value = value - 0x3A;
        } else if (value >= 0x40 && value < 0x47) {
            value = value - 0x40;
        } else if (value == 0x47 || value == 0x48) {
            value = 0x10;
        } else if (value == 0x49) {
            value = 0x11;
        } else {
            value = -1;
        }
    }

    if (value < 0) {
        value = 0;
    }
    if (value > 0x11) {
        value = 0x11;
    }
    return value;
    }

    value = battle_debug_root->data_24->value_5A;
    return value;
}
