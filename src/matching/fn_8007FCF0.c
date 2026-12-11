typedef signed char s8;
typedef signed short s16;

typedef struct BattleSlotPayloadValue06Nested {
    char pad_00[0x6];
    s16 state_06;
} BattleSlotPayloadValue06Nested;

typedef struct BattleSlotPayloadValue06Owner {
    char pad_00[0x4C];
    BattleSlotPayloadValue06Nested *nested_4C;
} BattleSlotPayloadValue06Owner;

typedef struct BattleSlotPayloadValue06Object {
    char pad_00[0x24];
    BattleSlotPayloadValue06Owner *owner_24;
} BattleSlotPayloadValue06Object;

BattleSlotPayloadValue06Object *battle_character_find_by_id_or_first(s8 index);

s16 battle_slot_payload_value_06(int index) {
    return battle_character_find_by_id_or_first((s8)index)->owner_24->nested_4C->state_06;
}
