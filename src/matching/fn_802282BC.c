typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct InterpState {
    s32 enabled;
    f32 value;
    f32 velocity;
    f32 unused_c;
    f32 target;
    f32 duration;
    f32 damping;
} InterpState;

extern f32 angle_sine_16bit(s32 angle);
static const f64 lbl_8034C5F8 = 0.005444444444444445;
static const f64 lbl_8034C600 = 65536.0;
static const f64 lbl_8034C608 = 3.14159265;
static const f32 lbl_8034C610 = 2.0f;

f32 spring_value_step(InterpState *state) {
    f32 denom_base;
    f64 denom_scale;
    f64 value_scale;
    f32 new_velocity;

    if (state->enabled == 0) {
        return state->value;
    }

    new_velocity = state->velocity + (f32)(lbl_8034C5F8 * angle_sine_16bit((s32)(state->target - state->value)));
    denom_base = lbl_8034C610;
    denom_scale = lbl_8034C608;
    value_scale = lbl_8034C600;

    state->velocity = new_velocity;
    state->velocity *= state->damping;
    state->value += (f32)(value_scale * (state->velocity / (denom_scale * (denom_base * state->duration))));

    return state->value;
}
