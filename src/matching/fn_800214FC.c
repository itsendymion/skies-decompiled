typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleCharacterSwitchEventByIdState {
    s8 index_00;
} BattleCharacterSwitchEventByIdState;

typedef struct BattleCharacterSwitchEventByIdMiddle {
    char pad_00[0x4C];
    BattleCharacterSwitchEventByIdState *state_4C;
} BattleCharacterSwitchEventByIdMiddle;

typedef struct BattleCharacterSwitchEventByIdObject {
    char pad_00[0x24];
    BattleCharacterSwitchEventByIdMiddle *middle_24;
} BattleCharacterSwitchEventByIdObject;

extern BattleCharacterSwitchEventByIdObject *battle_character_tasks[14];
extern int battle_object_switch_to_event(BattleCharacterSwitchEventByIdObject *object, s16 event, s32 value);

static inline BattleCharacterSwitchEventByIdObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterSwitchEventByIdObject *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

static inline BattleCharacterSwitchEventByIdObject *find_object_or_default(s8 value)
{
    BattleCharacterSwitchEventByIdObject *object = find_object(value);

    return object != 0 ? object : find_object(0);
}

int battle_character_switch_event_by_id(s8 value, s16 event, s32 argument)
{
    return battle_object_switch_to_event(find_object_or_default(value), event, argument);
}
