typedef unsigned char u8;

typedef struct Vec3f800C4F1C {
    float x;
    float y;
    float z;
} Vec3f800C4F1C;

extern void camera_tracked_actor_pose(Vec3f800C4F1C *position, void *rotation);
extern void camera_kind4_checked_point(Vec3f800C4F1C *output, void *object);
extern const float lbl_80349098;
extern const float lbl_8034909C;
extern void vector_step_toward(Vec3f800C4F1C *current,
                        Vec3f800C4F1C *target, float first, float second);
extern void camera_rotation_from_basis(void *transform, void *position,
                        void *basis, void *output);

void camera_kind4_update(u8 *object)
{
    Vec3f800C4F1C output;
    Vec3f800C4F1C current;
    Vec3f800C4F1C target;

    current.x = *(float *)(object + 0x4C) - *(float *)(object + 0x0C);
    current.y = *(float *)(object + 0x50) - *(float *)(object + 0x10);
    current.z = *(float *)(object + 0x54) - *(float *)(object + 0x14);

    camera_tracked_actor_pose((Vec3f800C4F1C *)(object + 0x0C), 0);
    camera_kind4_checked_point(&output, object);

    target.x = output.x - *(float *)(object + 0x0C);
    target.y = output.y - *(float *)(object + 0x10);
    target.z = output.z - *(float *)(object + 0x14);

    vector_step_toward(&current, &target, lbl_80349098, lbl_8034909C);

    *(float *)(object + 0x4C) = *(float *)(object + 0x0C) + current.x;
    *(float *)(object + 0x50) = *(float *)(object + 0x10) + current.y;
    *(float *)(object + 0x54) = *(float *)(object + 0x14) + current.z;

    camera_rotation_from_basis(object + 0x40, object + 0x24, object + 0x4C,
                object + 0xA0);
}
