typedef float f32;
typedef signed int s32;

typedef struct Fn80158200Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn80158200Vec;

typedef struct Fn80158200State {
    s32 active;
    char pad_4[0x10];
    Fn80158200Vec position;
    s32 words[3];
} Fn80158200State;

/*
 * Arms an emitter state: active flag, position and integer rotation.
 */
void ship_emitter_arm(Fn80158200State *state, Fn80158200Vec *position, s32 *words) {
    state->active = 1;
    state->position.x = position->x;
    state->position.y = position->y;
    state->position.z = position->z;
    state->words[0] = words[0];
    state->words[1] = words[1];
    state->words[2] = words[2];
}
