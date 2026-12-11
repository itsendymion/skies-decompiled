typedef float f32;
typedef signed int s32;

typedef struct ShipEmitterArmVec {
    f32 x;
    f32 y;
    f32 z;
} ShipEmitterArmVec;

typedef struct ShipEmitterArmState {
    s32 active;
    char pad_4[0x10];
    ShipEmitterArmVec position;
    s32 words[3];
} ShipEmitterArmState;

/*
 * Arms an emitter state: active flag, position and integer rotation.
 */
void ship_emitter_arm(ShipEmitterArmState *state, ShipEmitterArmVec *position, s32 *words) {
    state->active = 1;
    state->position.x = position->x;
    state->position.y = position->y;
    state->position.z = position->z;
    state->words[0] = words[0];
    state->words[1] = words[1];
    state->words[2] = words[2];
}
