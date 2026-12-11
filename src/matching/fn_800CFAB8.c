typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipReverseSpeedStepVector {
    f32 x;
    f32 y;
    f32 z;
} ShipReverseSpeedStepVector;

typedef struct ShipReverseSpeedStepState {
    char pad_000[0x44];
    u32 field_044;
    char pad_048[0x24];
    u32 field_06C;
    char pad_070[0xF4];
    f32 field_164;
} ShipReverseSpeedStepState;

typedef struct ShipReverseSpeedStepInput {
    char pad_000[0x8];
    f32 field_008;
    f32 field_00C;
    f32 field_010;
} ShipReverseSpeedStepInput;

extern const f32 lbl_80349310;
extern const f32 lbl_8034931C;
extern const f32 lbl_80349350;
extern const f32 lbl_80349354;
extern const f32 lbl_80349358;
extern const f32 lbl_8034935C;
extern const f32 lbl_80349360;

extern double __fabs(double value);
extern s32 angle_ease_toward(s32 target, s32 current, f32 step);
extern void rotation_length_vector(ShipReverseSpeedStepVector *output,
                        const s32 rotation[3], f32 angle);

f32 ship_reverse_speed_step(ShipReverseSpeedStepVector *output, ShipReverseSpeedStepState *state,
                 f32 step_scale, ShipReverseSpeedStepInput *input) {
    f32 value;
    f32 scale;

    state->field_044 = angle_ease_toward(0, state->field_044, lbl_80349350);
    state->field_06C = angle_ease_toward(0, state->field_06C, lbl_80349350);
    input->field_00C = lbl_80349310;

    if (lbl_80349310 > step_scale) {
        value = state->field_164 +
                lbl_80349354 * (step_scale * lbl_8034935C);
        scale = lbl_8034931C * -input->field_008;
        if (value < scale) {
            value = scale;
        }
        rotation_length_vector(output, (const s32 *)&state->field_044, -value);
    } else {
        if (lbl_80349310 < step_scale) {
            scale = step_scale * lbl_8034935C;
        } else {
            scale = (f32)__fabs((double)input->field_010) + lbl_80349360;
        }
        value = state->field_164 + lbl_8034931C * scale;

        if (lbl_80349310 <= value) {
            output->z = lbl_80349310;
            value = lbl_80349310;
            output->y = lbl_80349310;
            output->x = lbl_80349310;
        } else {
            rotation_length_vector(output, (const s32 *)&state->field_044, -value);
        }
    }

    state->field_164 = value;
    return value;
}
