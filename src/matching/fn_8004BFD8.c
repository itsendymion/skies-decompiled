typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterEnableActionStateState {
    u8 pad_00[0xEC];
    u32 flags_EC;
    u32 flags_F0;
} BattleCharacterEnableActionStateState;

typedef struct BattleCharacterEnableActionStateOwner {
    u8 pad_00[0x4C];
    BattleCharacterEnableActionStateState* state_4C;
} BattleCharacterEnableActionStateOwner;

typedef struct BattleCharacterEnableActionStateObject {
    u8 pad_00[0x24];
    BattleCharacterEnableActionStateOwner* owner_24;
} BattleCharacterEnableActionStateObject;

typedef struct BattleCharacterEnableActionStateSourceState {
    u8 pad_00[0x5A];
    u8 index_5A;
} BattleCharacterEnableActionStateSourceState;

typedef struct BattleCharacterEnableActionStateSourceOwner {
    u8 pad_00[0x4C];
    BattleCharacterEnableActionStateSourceState* state_4C;
} BattleCharacterEnableActionStateSourceOwner;

typedef struct BattleCharacterEnableActionStateSource {
    u8 pad_00[0x24];
    BattleCharacterEnableActionStateSourceOwner* owner_24;
} BattleCharacterEnableActionStateSource;

BattleCharacterEnableActionStateObject* battle_character_find_by_id_or_first(int index);
int battle_character_start_action_motion(BattleCharacterEnableActionStateObject* object, int action, int slot);

void battle_character_enable_action_state(BattleCharacterEnableActionStateSource* source) {
    BattleCharacterEnableActionStateObject* object;
    BattleCharacterEnableActionStateState* state;

    object = battle_character_find_by_id_or_first(source->owner_24->state_4C->index_5A);
    state = object->owner_24->state_4C;
    state->flags_F0 |= 0x00400000;
    state->flags_EC |= 1;

    if (battle_character_start_action_motion(object, 0x20, -1) == 0 &&
        battle_character_start_action_motion(object, 0xB, -1) == 0) {
        state->flags_EC &= ~1U;
    }
}
