typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_8034C378;
extern const f32 lbl_8034C37C;

extern void bezier_handles_smooth(Vec3 *first, Vec3 *second, Vec3 *out);

#pragma fp_contract on
void bezier_handles_from_points(s32 count, Vec3 **points, Vec3 **outputs)
{
    Vec3 **point;
    Vec3 **output;
    s32 i;

    point = points;
    output = outputs;
    for (i = 0; i < count - 1; i++) {
        output[0]->x = lbl_8034C378 *
                       (lbl_8034C37C * point[0]->x + point[1]->x);
        output[0]->y = lbl_8034C378 *
                       (lbl_8034C37C * point[0]->y + point[1]->y);
        output[0]->z = lbl_8034C378 *
                       (lbl_8034C37C * point[0]->z + point[1]->z);

        output[1]->x = lbl_8034C378 *
                       (lbl_8034C37C * point[1]->x + point[0]->x);
        output[1]->y = lbl_8034C378 *
                       (lbl_8034C37C * point[1]->y + point[0]->y);
        output[1]->z = lbl_8034C378 *
                       (lbl_8034C37C * point[1]->z + point[0]->z);

        point++;
        output += 2;
    }

    for (i = 1; i < count - 1; i++) {
        bezier_handles_smooth(outputs[2 * i - 1], points[i], outputs[2 * i]);
    }
}
