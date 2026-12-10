typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80021784State {
    char pad_00[6];
    s16 field_06;
    s16 field_08;
    char pad_0A[0xA];
    s16 field_14;
    s16 field_16;
    char pad_18[0xD4];
    u32 flags_EC;
} Fn80021784State;

typedef struct Fn80021784Middle {
    char pad_00[0x4C];
    Fn80021784State *state_4C;
} Fn80021784Middle;

typedef struct Fn80021784Object {
    char pad_00[0x24];
    Fn80021784Middle *middle_24;
} Fn80021784Object;

extern void battle_actor_run_action_step(Fn80021784Object *object);

void battle_actor_restore_pending_and_advance(Fn80021784Object *object) {
    Fn80021784State *state = object->middle_24->state_4C;

    if (state->flags_EC & 0x8000) {
        state->flags_EC &= ~0x8000U;
        state->field_06 = state->field_14;
        state->field_08 = state->field_16;
    }

    battle_actor_run_action_step(object);
}
