typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleSpecialMenuFillEntry {
    u8 active;
    s8 value_01;
    u8 pad_02[2];
    s16 type_04;
    u8 pad_06[2];
    void *resource_08;
    void *aux_0C;
} BattleSpecialMenuFillEntry;

typedef struct BattleSpecialMenuFillState {
    u8 count;
    u8 field_01;
    u8 field_02;
    u8 pad_03[3];
    u8 field_06;
    u8 field_07;
    BattleSpecialMenuFillEntry entries[8];
} BattleSpecialMenuFillState;

extern s8 battle_menu_readiness;
extern s16 *party_spirit;
extern u8 magic_records[];
extern u8 magic_descriptions[];

void battle_special_menu_fill(BattleSpecialMenuFillState *state) {
    s16 value;
    s32 count;
    s32 index;
    BattleSpecialMenuFillEntry *entry;

    state->field_01 = 0;
    count = 0;
    value = party_spirit[5];

    if (battle_menu_readiness == 2 || battle_menu_readiness == 5) {
        entry = &state->entries[count];
        entry->type_04 = 0x3D;
        entry->resource_08 = magic_records + 0xB70;
        entry->value_01 = value;
        entry->aux_0C = *(void **)(magic_descriptions + 0xF4);
        entry->active = 1;
        count = 1;
    }

    if (battle_menu_readiness == 3 || battle_menu_readiness == 5) {
        entry = &state->entries[count];
        entry->type_04 = 0x3C;
        entry->resource_08 = magic_records + 0xB40;
        entry->value_01 = value;
        entry->aux_0C = *(void **)(magic_descriptions + 0xF0);
        entry->active = 1;
        count++;
    }

    state->count = (u8)count;
    for (index = count; index < 8; index++) {
        state->entries[index].type_04 = -1;
        state->entries[index].resource_08 = 0;
        state->entries[index].value_01 = -1;
        state->entries[index].active = 0;
    }

    state->field_02 = 1;
    state->field_06 = 0;
    state->field_07 = 0;
}
