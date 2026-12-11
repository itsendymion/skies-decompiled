typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActorRestorePendingAndAdvanceState {
    char pad_00[6];
    s16 field_06;
    s16 field_08;
    char pad_0A[0xA];
    s16 field_14;
    s16 field_16;
    char pad_18[0xD4];
    u32 flags_EC;
} BattleActorRestorePendingAndAdvanceState;

typedef struct BattleActorRestorePendingAndAdvanceMiddle {
    char pad_00[0x4C];
    BattleActorRestorePendingAndAdvanceState *state_4C;
} BattleActorRestorePendingAndAdvanceMiddle;

typedef struct BattleActorRestorePendingAndAdvanceObject {
    char pad_00[0x24];
    BattleActorRestorePendingAndAdvanceMiddle *middle_24;
} BattleActorRestorePendingAndAdvanceObject;

extern void battle_actor_run_action_step(BattleActorRestorePendingAndAdvanceObject *object);

void battle_actor_restore_pending_and_advance(BattleActorRestorePendingAndAdvanceObject *object) {
    BattleActorRestorePendingAndAdvanceState *state = object->middle_24->state_4C;

    if (state->flags_EC & 0x8000) {
        state->flags_EC &= ~0x8000U;
        state->field_06 = state->field_14;
        state->field_08 = state->field_16;
    }

    battle_actor_run_action_step(object);
}
