typedef signed char s8;
typedef unsigned int u32;

typedef struct BattleCharactersClearControlFlagState {
    char pad_00[0xF0];
    u32 flags_F0;
} BattleCharactersClearControlFlagState;

typedef struct BattleCharactersClearControlFlagInner {
    char pad_00[0x4C];
    BattleCharactersClearControlFlagState *state_4C;
} BattleCharactersClearControlFlagInner;

typedef struct BattleCharactersClearControlFlagObject {
    char pad_00[0x24];
    BattleCharactersClearControlFlagInner *inner_24;
} BattleCharactersClearControlFlagObject;

extern BattleCharactersClearControlFlagObject *battle_character_tasks[];

void battle_characters_clear_control_flag(void) {
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharactersClearControlFlagObject *object = battle_character_tasks[index];

        if (object != 0) {
            object->inner_24->state_4C->flags_F0 &= ~0x00400000;
        }
    }
}
