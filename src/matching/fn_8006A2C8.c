typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionDamageWithPendingEffectState {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
    s16 pending;
    s16 lower;
    s16 upper;
} BattleActionDamageWithPendingEffectState;

typedef struct BattleActionDamageWithPendingEffectObject {
    unsigned char pad_00[0x24];
    BattleActionDamageWithPendingEffectState *state;
} BattleActionDamageWithPendingEffectObject;

typedef struct BattleActionDamageWithPendingEffectSource {
    unsigned char pad_00[0x14];
    s32 position;
    unsigned char pad_18[4];
    u32 flags;
} BattleActionDamageWithPendingEffectSource;

extern BattleActionDamageWithPendingEffectObject *battle_piece_tasks[];
extern BattleActionDamageWithPendingEffectSource *battle_members[];

extern void battle_action_damage(int arg0, s16 index, int arg2, int operation);

void battle_action_damage_with_pending_effect(int arg0, s16 index, int arg2, s8 value)
{
    BattleActionDamageWithPendingEffectState *state = battle_piece_tasks[index]->state;

    if (battle_members[index]->flags & 0x2100) {
        state->value = -1;
        state->position = -1;
    } else {
        state->pending = value;
    }

    battle_action_damage(arg0, index, arg2, 0);

    if (battle_members[index]->position -
            battle_piece_tasks[index]->state->position <= 0) {
        state->value = 0;
        state->pending = -1;
        state->lower = -1;
        state->upper = -1;
    }
}
