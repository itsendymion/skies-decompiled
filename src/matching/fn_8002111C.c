typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterApplyModeByIdState {
    s8 kind_00;
    char pad_01[0xEB];
    u32 flags_EC;
} BattleCharacterApplyModeByIdState;

typedef struct BattleCharacterApplyModeByIdMiddle {
    char pad_00[0x4C];
    BattleCharacterApplyModeByIdState *state_4C;
} BattleCharacterApplyModeByIdMiddle;

typedef struct BattleCharacterApplyModeByIdObject {
    char pad_00[0x24];
    BattleCharacterApplyModeByIdMiddle *middle_24;
} BattleCharacterApplyModeByIdObject;

extern BattleCharacterApplyModeByIdObject *battle_character_tasks[];
extern int battle_object_switch_to_event(BattleCharacterApplyModeByIdObject *object, s16 mode, s16 value);

static inline BattleCharacterApplyModeByIdObject *find_object(s8 key)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterApplyModeByIdObject *entry = battle_character_tasks[index];

        if (entry != 0 && entry->middle_24->state_4C->kind_00 == key) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

int battle_character_apply_mode_by_id(s8 key, s16 value, s16 mode)
{
    BattleCharacterApplyModeByIdObject *object;

    object = find_object(key);
    object = object != 0 ? object : find_object(0);
    object->middle_24->state_4C->flags_EC &= ~1u;

    switch (mode) {
    case 0x18:
    case 8:
    case 0x1D:
        object = find_object(key);
        object = object != 0 ? object : find_object(0);
        if (battle_object_switch_to_event(object, 0x20, value) == 0) {
            object = find_object(key);
            object = object != 0 ? object : find_object(0);
            return battle_object_switch_to_event(object, 0x0B, value);
        }

        return 1;
    default:
        break;
    }

    object = find_object(key);
    object = object != 0 ? object : find_object(0);
    return battle_object_switch_to_event(object, 0x0B, value);
}
