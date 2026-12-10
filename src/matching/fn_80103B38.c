typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 lbl_80349B34;

extern f32 vector_length(Vec3f *vector);
extern f32 vector_normalise(Vec3f *vector);
extern f32 vector_dot_product(Vec3f *first, Vec3f *second);

f32 vector_fraction_along(Vec3f *arg0, Vec3f *arg1) {
    f32 result = lbl_80349B34;
    f32 length;
    Vec3f second;
    Vec3f first;

    if (arg0 != 0 && arg1 != 0) {
        first.x = arg0->x;
        first.y = arg0->y;
        first.z = arg0->z;
        second.x = arg1->x;
        second.y = arg1->y;
        second.z = arg1->z;
        length = vector_length(&second);

        if (lbl_80349B34 != length) {
            vector_normalise(&second);
            first.x /= length;
            first.y /= length;
            first.z /= length;
            result = vector_dot_product(&first, &second);
        }
    }

    return result;
}
