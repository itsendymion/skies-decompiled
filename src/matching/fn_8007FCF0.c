typedef signed char s8;
typedef signed short s16;

typedef struct Fn8007FCF0Nested {
    char pad_00[0x6];
    s16 state_06;
} Fn8007FCF0Nested;

typedef struct Fn8007FCF0Owner {
    char pad_00[0x4C];
    Fn8007FCF0Nested *nested_4C;
} Fn8007FCF0Owner;

typedef struct Fn8007FCF0Object {
    char pad_00[0x24];
    Fn8007FCF0Owner *owner_24;
} Fn8007FCF0Object;

Fn8007FCF0Object *battle_character_find_by_id_or_first(s8 index);

s16 battle_slot_payload_value_06(int index) {
    return battle_character_find_by_id_or_first((s8)index)->owner_24->nested_4C->state_06;
}
