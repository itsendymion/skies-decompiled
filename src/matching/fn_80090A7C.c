typedef signed int s32;
typedef float f32;
typedef struct { f32 x; f32 y; f32 z; } GridCellCentreVec3;

void grid_cell_centre(const GridCellCentreVec3 *input, GridCellCentreVec3 *output)
{
    s32 column;
    s32 row;

    column = (s32)((8400.0f - input->x) / 2400.0f);
    row = (s32)((7200.0f - input->z) / 2400.0f);
    output->x = 8400.0f + ((f32)(s32)(-(2400.0f * (f32)column)) - 1200.0f);
    output->y = 0.0f;
    output->z = 7200.0f + ((f32)(s32)(-(2400.0f * (f32)row)) - 1200.0f);
}
