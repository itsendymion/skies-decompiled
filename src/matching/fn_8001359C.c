typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 battle_characters_bounding_square(Vec3f *vector, f32 *first, f32 *second, int selector);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern const f32 lbl_803481B8;
extern const f32 lbl_80348210;

f32 battle_camera_extent_selector_1(Vec3f *destination, f32 *magnitude) {
    Vec3f vector;
    f32 second;
    f32 first;
    f32 result;

    result = battle_characters_bounding_square(&vector, &first, &second, 1);

    if (first > second) {
        *magnitude = first;
    } else {
        *magnitude = second;
    }

    *magnitude = lbl_80348210 * *magnitude;
    vector.y = lbl_803481B8;
    battle_vector_copy(&vector, destination);

    return result;
}
