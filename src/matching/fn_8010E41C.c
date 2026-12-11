typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct PointSectorFromFacingOriginVec3f {
    f32 x;
    f32 y;
    f32 z;
} PointSectorFromFacingOriginVec3f;

typedef f32 Fn8010E41CMatrix[4][4];

extern PointSectorFromFacingOriginVec3f facing_sector_origin;
extern PointSectorFromFacingOriginVec3f facing_sector_probe;
extern f32 facing_sector_turn_degrees;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D74;
extern const f32 lbl_80349D5C;

extern void render_matrix_set_identity(Fn8010E41CMatrix matrix);
extern void render_matrix_rotate_zyx(Fn8010E41CMatrix matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Fn8010E41CMatrix matrix, PointSectorFromFacingOriginVec3f *input, PointSectorFromFacingOriginVec3f *output);
extern s32 angle_yaw_of_xz(f32 x, f32 z);

s32 point_sector_from_facing_origin(PointSectorFromFacingOriginVec3f *origin, s32 *angles, PointSectorFromFacingOriginVec3f *point)
{
    Fn8010E41CMatrix matrix;
    PointSectorFromFacingOriginVec3f output;
    PointSectorFromFacingOriginVec3f input;
    s32 result;
    s32 turn;
    /* Two scratch values shared by the three axes; the y axis uses them in the
       opposite roles (retail register assignment). */
    f32 a;
    f32 b;

    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, angles[0], angles[1], angles[2]);
    input.x = lbl_80349D44;
    input.y = lbl_80349D44;
    input.z = lbl_80349D74;
    render_matrix_transform_point(matrix, &input, &output);
    a = point->x;
    b = output.x + origin->x;
    facing_sector_origin.x = origin->x;
    facing_sector_probe.x = b;
    input.x = a - b;
    b = point->y;
    a = output.y;
    a = a + origin->y;
    facing_sector_origin.y = origin->y;
    facing_sector_probe.y = a;
    input.y = b - a;
    a = point->z;
    b = output.z + origin->z;
    facing_sector_origin.z = origin->z;
    facing_sector_probe.z = b;
    input.z = a - b;
    result = angle_yaw_of_xz(input.x, input.z);
    turn = (result - angles[1] + 0x8000) & 0xFFFF;
    facing_sector_turn_degrees = lbl_80349D5C * (f32)turn;
    if (turn < 0x2AAA || turn >= 0xD555) {
        result = 0;
    } else if (turn >= 0x2AAA && turn < 0x4000) {
        result = 1;
    } else if (turn >= 0x471C && turn < 0xB8E3) {
        result = 2;
    } else if (turn >= 0xB8E3 && turn < 0xD555) {
        result = 3;
    }
    return result;
}
