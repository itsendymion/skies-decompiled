typedef float f32;
typedef int s32;
typedef unsigned int u32;

typedef struct ShipVerticalSpeedStepVector {
    f32 x;
    f32 y;
    f32 z;
} ShipVerticalSpeedStepVector;

typedef struct ShipVerticalSpeedStepState {
    char pad0[0x44];
    u32 field_44;
    char pad48[0x18];
    f32 field_60;
} ShipVerticalSpeedStepState;

typedef struct ShipVerticalSpeedStepInput {
    char pad0[0x8];
    f32 field_08;
    char pad0C[0x4];
    f32 field_10;
} ShipVerticalSpeedStepInput;

extern f32 lbl_80349310;
extern f32 lbl_8034931C;
extern f32 lbl_80349350;
extern f32 lbl_80349354;
extern f32 lbl_80349358;
extern f32 lbl_8034935C;

extern u32 angle_ease_toward(s32 arg0, u32 arg1, f32 arg2);

f32 ship_vertical_speed_step(ShipVerticalSpeedStepVector *out, ShipVerticalSpeedStepState *state,
                 f32 step_scale, ShipVerticalSpeedStepInput *input) {
    f32 value;

    state->field_44 = angle_ease_toward(0, state->field_44, lbl_80349350);

    if (lbl_80349310 != input->field_10) {
        f32 limit;

        value = state->field_60 + lbl_80349354 * input->field_10;
        limit = input->field_08 * lbl_8034931C;
        if (value > limit) {
            value = limit;
        } else if (value < -limit) {
            value = -limit;
        }
    } else {
        f32 current = state->field_60;

        if (lbl_80349310 != current) {
            f32 zero;
            f32 step;

            if (lbl_80349310 >= step_scale) {
                step = lbl_80349358;
            } else {
                step = step_scale * lbl_8034935C;
                step = lbl_8034931C * step;
            }

            zero = lbl_80349310;
            if (zero < current) {
                value = current - step;
                if (zero > value) {
                    value = zero;
                }
            } else {
                value = current + step;
                if (zero < value) {
                    value = zero;
                }
            }
        } else {
            value = lbl_80349310;
        }
    }

    state->field_60 = value;
    {
        f32 zero = lbl_80349310;

        out->y = value;
        out->z = zero;
        out->x = zero;
    }

    return value;
}
