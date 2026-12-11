typedef unsigned short u16;
typedef int s32;
typedef float f32;

typedef struct ShipSteerBarrierDispatchOutput {
    f32 x;
    f32 unused_04;
    f32 z;
} ShipSteerBarrierDispatchOutput;

typedef struct ShipSteerBarrierDispatchInput {
    f32 unused_00;
    f32 value;
} ShipSteerBarrierDispatchInput;

typedef struct ShipSteerBarrierDispatchState {
    unsigned char pad_00[0x5C];
    f32 value_5C;
    unsigned char pad_60[0x4];
    f32 value_64;
} ShipSteerBarrierDispatchState;

typedef struct ShipSteerBarrierDispatchFlags {
    unsigned char pad_00[0x24];
    u16 flags;
} ShipSteerBarrierDispatchFlags;

extern const f32 lbl_80349318;
extern const f32 lbl_80349320;
extern const f32 lbl_80349334;
extern const f32 lbl_80349338;
extern f32 ship_barrier_distance;

extern s32 ship_steer_off_barrier_near(ShipSteerBarrierDispatchInput *, ShipSteerBarrierDispatchState *, ShipSteerBarrierDispatchFlags *);
extern s32 ship_steer_off_barrier(ShipSteerBarrierDispatchInput *, ShipSteerBarrierDispatchState *, ShipSteerBarrierDispatchFlags *);

void ship_steer_barrier_dispatch(ShipSteerBarrierDispatchOutput *output, ShipSteerBarrierDispatchInput *input,
                 ShipSteerBarrierDispatchState *state, ShipSteerBarrierDispatchFlags *flags) {
    s32 result = 0;

    if (lbl_80349318 >= input->value) {
        s32 mode;
        u16 value = flags->flags;

        if (value & 0x8000) {
            switch ((value >> 8) & 0x7F) {
            case 0:
            case 2:
                mode = 1;
                break;
            case 1:
            case 3:
            case 30:
                mode = 2;
                break;
            case 4:
            case 6:
                if (lbl_80349320 <= input->value) {
                    mode = 1;
                } else {
                    mode = 0;
                }
                break;
            case 5:
            case 7:
                if (lbl_80349320 <= input->value) {
                    mode = 2;
                } else {
                    mode = 0;
                }
                break;
            default:
                mode = 0;
                break;
            }

            if (mode == 1) {
                result = ship_steer_off_barrier_near(input, state, flags);
            } else if (mode == 2) {
                result = ship_steer_off_barrier(input, state, flags);
            }
        }
    }

    if (result == 0) {
        state->value_5C *= lbl_80349334;
        state->value_64 *= lbl_80349334;
    } else {
        ship_barrier_distance = lbl_80349338;
    }

    output->x += state->value_5C;
    output->z += state->value_64;
}
