typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern const f32 lbl_80348B20;
extern const f32 lbl_80348B24;
extern const f32 lbl_80348B28;
extern const f32 lbl_80348B2C;
extern const f32 lbl_80348B38;

void world_cell_centre_position(const Vec3i* input, Vec3f* output)
{
    output->x =
        lbl_80348B2C + lbl_80348B24 * -(f32)input->x - lbl_80348B28;
    output->y = lbl_80348B38;
    output->z =
        lbl_80348B20 + lbl_80348B24 * -(f32)input->z - lbl_80348B28;
}
