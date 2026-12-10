typedef signed int s32;
typedef float f32;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Vec3i { s32 x; s32 y; s32 z; } Vec3i;

extern const f32 lbl_80348B2C;
extern const f32 lbl_80348B24;
extern const f32 lbl_80348B20;

void world_position_to_cell(const Vec3f *input, Vec3i *output)
{
    output->x = (s32)((lbl_80348B2C - input->x) / lbl_80348B24);
    output->y = 0;
    output->z = (s32)((lbl_80348B20 - input->z) / lbl_80348B24);
}
