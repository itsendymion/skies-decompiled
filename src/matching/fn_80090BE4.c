typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct GridCellStepsPosition {
    f32 x_00;
    u8 pad_04[4];
    f32 z_08;
} GridCellStepsPosition;

typedef struct GridCellStepsState {
    s32 x_00;
    u8 pad_04[4];
    s32 z_08;
} GridCellStepsState;

extern const f32 lbl_80348B20;
extern const f32 lbl_80348B2C;
extern const f32 lbl_80348B44;
extern double __fabs(double value);

s32 grid_cell_steps(GridCellStepsPosition *position, GridCellStepsState *state)
{
    s32 x;
    s32 z;
    f32 absolute;

    x = state->x_00 - (s32)((lbl_80348B2C - position->x_00) / 2400.0f);
    z = (s32)((lbl_80348B20 - position->z_08) / 2400.0f);
    state->x_00 = x;

    if (state->x_00 <= -6) {
        state->x_00 = 1;
    } else if (state->x_00 >= 6) {
        state->x_00 = -1;
    }

    state->z_08 -= z;
    if (state->z_08 <= -5) {
        state->z_08 = 1;
    } else if (state->z_08 >= 5) {
        state->z_08 = -1;
    }

    if (state->x_00 == 0 && state->z_08 == 0) {
        return 0x43;
    }

    absolute = __fabs((f32)state->x_00);
    if (absolute <= lbl_80348B44) {
        absolute = __fabs((f32)state->z_08);
        if (absolute <= lbl_80348B44) {
            return 0x41;
        }
    }

    return 0x4E;
}
