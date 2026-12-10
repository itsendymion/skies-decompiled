typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

extern void battle_point_transform_optional(
    const Vec3f *source, Vec3f *destination, void *constraint);
extern void battle_vector_copy(const Vec3f *source, Vec3f *destination);
extern void battle_camera_copy_eye(Vec3f *destination);
extern void direction_angles_from_a_to_b(
    void *context, const Vec3f *previous, const Vec3f *current);

void battle_context_apply_vector_pair(
    void *context, const Vec3f *source, void *constraint)
{
    Vec3f current;
    Vec3f previous;

    if (constraint != 0) {
        battle_point_transform_optional(source, &previous, constraint);
    } else {
        battle_vector_copy(source, &previous);
    }
    battle_camera_copy_eye(&current);
    direction_angles_from_a_to_b(context, &previous, &current);
}
