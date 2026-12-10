typedef signed short s16;
typedef unsigned int u32;

typedef struct State {
    char pad0[0x6];
    s16 field6;
    s16 field8;
    char padA[0xA];
    s16 field14;
    s16 field16;
    char pad18[0xD4];
    u32 flags;
} State;

typedef struct Inner {
    char pad0[0x4C];
    State *state;
} Inner;

typedef struct Outer {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Reads the effective pair: pending +0x14/+0x16 while flag 0x8000 of +0xEC
   is set, else current +0x06/+0x08. */
void battle_actor_effective_mode(Outer *obj, s16 *out0, s16 *out1) {
    State *state = obj->inner->state;

    if (state->flags & 0x00008000u) {
        *out0 = state->field14;
        *out1 = state->field16;
        return;
    }

    *out0 = state->field6;
    *out1 = state->field8;
}
