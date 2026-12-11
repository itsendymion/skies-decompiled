typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionLinkedEffectOrDamageState {
    unsigned char pad_00[0x46];
    s16 value;
} BattleActionLinkedEffectOrDamageState;

typedef struct BattleActionLinkedEffectOrDamageObject {
    unsigned char pad_00[0x24];
    BattleActionLinkedEffectOrDamageState *state;
} BattleActionLinkedEffectOrDamageObject;

typedef struct BattleActionLinkedEffectOrDamageSource {
    unsigned char pad_00[0x1C];
    u32 flags;
    unsigned char pad_20[0x22];
    s16 linkedValue;
} BattleActionLinkedEffectOrDamageSource;

typedef struct BattleActionLinkedEffectOrDamageStatus {
    unsigned char pad_00[8];
    s8 value;
    unsigned char pad_09[7];
} BattleActionLinkedEffectOrDamageStatus;

extern BattleActionLinkedEffectOrDamageObject *battle_piece_tasks[];
extern BattleActionLinkedEffectOrDamageSource *battle_members[];
extern BattleActionLinkedEffectOrDamageStatus battle_slots[];

extern void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

void battle_action_linked_effect_or_damage(s32 arg0, s16 index, s32 arg2, s8 value)
{
    BattleActionLinkedEffectOrDamageSource *source;
    s32 slot = index;
    BattleActionLinkedEffectOrDamageObject **objects = battle_piece_tasks;
    BattleActionLinkedEffectOrDamageSource **sources = battle_members;
    BattleActionLinkedEffectOrDamageState *state = objects[slot]->state;
    source = sources[slot];

    if (source->linkedValue != 0 && !(source->flags & 0x40)) {
        state->value = value;
        battle_slots[slot].value = 5;
    } else {
        value = 0;
        battle_action_damage(arg0, index, arg2, value);
        state->value = -1;
    }
}
