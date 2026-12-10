typedef signed char s8;
typedef unsigned char u8;

typedef struct State {
    char pad0[0x4];
    u8 field4;
} State;

typedef struct Inner {
    char pad0[0x4C];
    State *state;
} Inner;

typedef struct Outer {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Returns whether `value` equals the actor state byte +0x04. */
int battle_actor_state_byte_equals(s8 value, Outer *obj) {
    return value == (s8)obj->inner->state->field4;
}
