typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct AngleStepMinimumState {
    u8 pad_000[0x44];
    int current[3];
    u8 pad_050[0x0C];
    f32 progress_5C;
    f32 progress_60;
    f32 progress_64;
    int step[3];
    u8 pad_074[0x9C];
    int target[3];
    u8 pad_11C[0x74];
    f32 speed_190;
} AngleStepMinimumState;

extern const f32 lbl_8034AAF4;
extern const f32 lbl_8034AB00;

extern void *memset(void *destination, int value, u32 size);

/* Minimum per-frame step (0xB6) in the direction of the remaining s16 delta. */
static inline int step_sign(AngleStepMinimumState *state, unsigned int axis)
{
    int step = 0;

    if (state != 0 && axis < 3) {
        s16 delta = (s16)(state->target[axis] - state->current[axis]);
        if (delta < 0) {
            step = -0xB6;
        } else if (delta > 0) {
            step = 0xB6;
        }
    }
    return step;
}

/* Same computation as angle_triple_set_steps, inlined here by the retail compiler. */
static inline void set_steps(AngleStepMinimumState *state, int value)
{
    int i;
    s16 divisor;

    if (state == 0) {
        return;
    }
    if (value <= 0) {
        value = 1;
    }
    divisor = (s16)value;

    for (i = 0; i < 3; i++) {
        s16 delta = (s16)(state->target[i] - state->current[i]);

        state->step[i] = (s16)(delta / divisor);
        if (state->step[i] == 0 && delta != 0) {
            state->step[i] = step_sign(state, i);
        }
    }
}

void angle_step_minimum(AngleStepMinimumState *state, int *target, int value, f32 *previous_speed)
{
    if (state != 0) {
        memset(state->step, 0, 0xC);
        state->progress_64 = lbl_8034AAF4;
        state->progress_60 = lbl_8034AAF4;
        state->progress_5C = lbl_8034AAF4;
        state->current[0] = (s16)state->current[0];
        state->current[1] = (s16)state->current[1];
        state->current[2] = (s16)state->current[2];
        state->target[0] = (s16)target[0];
        state->target[1] = (s16)target[1];
        state->target[2] = (s16)target[2];
        set_steps(state, value);
        if (previous_speed != 0) {
            *previous_speed = state->speed_190;
        }
        state->speed_190 = state->speed_190 * lbl_8034AB00;
    }
}
