typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleActiveStatusValueData {
    u8 padding_00[0x5C];
    s16 value_5C;
} BattleActiveStatusValueData;

typedef struct BattleActiveStatusValueRoot {
    u8 padding_00[0x24];
    BattleActiveStatusValueData *data_24;
} BattleActiveStatusValueRoot;

typedef struct BattleActiveStatusValueFallback {
    u8 padding_00[0x100];
    u8 value_100;
} BattleActiveStatusValueFallback;

extern BattleActiveStatusValueRoot *lbl_80347394;
extern BattleActiveStatusValueFallback *battle_members[];

s32 battle_active_status_value(s8 index) {
    s8 value;

    if (lbl_80347394 != 0) {
        value = lbl_80347394->data_24->value_5C;
        return value;
    }
    return battle_members[index]->value_100;
}
