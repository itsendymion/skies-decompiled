typedef signed int s32;
typedef float f32;

typedef struct ShipForwardSpeedStepVector {
    f32 x;
    f32 y;
    f32 z;
} ShipForwardSpeedStepVector;

typedef struct ShipForwardSpeedStepState {
    unsigned char pad_000[0x44];
    s32 angle_044;
    s32 timer_048;
    unsigned char pad_04C[0x20];
    s32 angle_06C;
    unsigned char pad_070[0xF4];
    f32 value_164;
} ShipForwardSpeedStepState;

typedef struct ShipForwardSpeedStepPacket {
    unsigned char pad_000[0x08];
    f32 limit_008;
    f32 delta_00C;
    f32 angle_010;
    f32 value_014;
} ShipForwardSpeedStepPacket;

__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_8034931C;
__declspec(section ".sdata2") extern const f32 lbl_80349350;
__declspec(section ".sdata2") extern const f32 lbl_80349354;
__declspec(section ".sdata2") extern const f32 lbl_8034935C;
__declspec(section ".sdata2") extern const f32 lbl_80349360;
__declspec(section ".sdata2") extern const f32 lbl_80349364;

extern double __fabs(double value);
extern s32 angle_ease_toward(s32 target, s32 current, f32 step);
extern s32 angle_difference_wrapped(s32 value, s32 offset);
extern void rotation_length_vector(ShipForwardSpeedStepVector *output,
                        const s32 rotation[3], f32 scale);

#pragma fp_contract on

f32 ship_forward_speed_step(ShipForwardSpeedStepVector *output,
                ShipForwardSpeedStepState *state,
                ShipForwardSpeedStepPacket *packet,
                f32 rate) {
    f32 value;
    f32 adjustment;

    if (lbl_80349310 < rate) {
        value = state->value_164 +
                lbl_80349354 * (rate * lbl_8034935C);
        if (packet->limit_008 < value) {
            value = packet->limit_008;
        }

        state->timer_048 -= (s32)packet->delta_00C;
        state->angle_06C = angle_ease_toward(
            (s32)(lbl_80349350 * -packet->delta_00C),
            state->angle_06C, lbl_80349350);
        state->angle_044 = angle_ease_toward(
            (s32)(lbl_80349364 * packet->angle_010),
            state->angle_044, lbl_80349350);

        if (lbl_80349310 != packet->delta_00C) {
            f32 scale = -state->value_164 / packet->limit_008;
            packet->value_014 = scale *
                (f32)angle_difference_wrapped(0, state->angle_06C);
        }

        rotation_length_vector(output, &state->angle_044, -value);
    } else {
        if (lbl_80349310 > rate) {
            adjustment = rate * lbl_8034935C;
        } else {
            f32 absolute_angle = (f32)__fabs(packet->angle_010);
            adjustment = -absolute_angle - lbl_80349360;
        }
        value = state->value_164 + lbl_8034931C * adjustment;

        state->angle_044 = angle_ease_toward(
            0, state->angle_044, lbl_80349350);
        state->angle_06C = angle_ease_toward(
            0, state->angle_06C, lbl_80349350);
        packet->delta_00C = lbl_80349310;

        if (lbl_80349310 >= value) {
            output->z = lbl_80349310;
            value = lbl_80349310;
            output->y = lbl_80349310;
            output->x = lbl_80349310;
        } else {
            rotation_length_vector(output, &state->angle_044, -value);
        }
    }

    state->value_164 = value;
    return value;
}

#pragma fp_contract reset
