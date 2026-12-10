typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn8008FFA4Vec3;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Fn8008FFA4Vec3i;


void world_position_in_cell(const Fn8008FFA4Vec3 *input, Fn8008FFA4Vec3 *output)
{
    s32 column;
    s32 row;
    f32 x;
    f32 z;

    column = (s32)((8400.0f - input->x) / 2400.0f);
    row = (s32)((7200.0f - input->z) / 2400.0f);
    x = 8400.0f + ((f32)(s32)(-(2400.0f * (f32)column)) - 1200.0f);
    z = 7200.0f + ((f32)(s32)(-(2400.0f * (f32)row)) - 1200.0f);
    output->x = input->x - x;
    output->y = input->y;
    output->z = input->z - z;
}
