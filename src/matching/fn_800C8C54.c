typedef signed int s32;
typedef unsigned char u8;
typedef double f64;
typedef float f32;

typedef struct MapCellOffsetClassifyPosition {
    f32 x_00;
    u8 pad_04[4];
    f32 z_08;
} MapCellOffsetClassifyPosition;

typedef struct MapCellOffsetClassifyState {
    s32 x_00;
    u8 pad_04[4];
    s32 z_08;
} MapCellOffsetClassifyState;

extern const f32 lbl_8034915C;
extern const f32 lbl_80349164;
extern const f32 lbl_80349170;
extern double __fabs(double value);

s32 map_cell_offset_classify(MapCellOffsetClassifyPosition *position, MapCellOffsetClassifyState *state)
{
    s32 x;
    s32 z;
    f32 absolute;

    x = state->x_00 - (s32)((lbl_80349164 - position->x_00) / 2400.0f);
    z = (s32)((lbl_80349170 - position->z_08) / 2400.0f);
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
    if (absolute <= lbl_8034915C) {
        absolute = __fabs((f32)state->z_08);
        if (absolute <= lbl_8034915C) {
            return 0x41;
        }
    }

    return 0x4E;
}
