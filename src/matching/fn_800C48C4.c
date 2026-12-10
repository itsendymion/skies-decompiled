typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Vec3f800C48C4 {
    float x;
    float y;
    float z;
} Vec3f800C48C4;

extern const float lbl_80349058;
extern const float lbl_80349078;
extern const float lbl_80349090;

extern void camera_tracked_actor_pose(void *position, void *rotation);
extern float math_signed_sqrt(double value);
extern void camera_rotation_from_points(s32 rotation[3], void *first, void *second);
extern void rotation_length_vector(void *output, void *input, float scale);
extern void camera_motion_state_init(void *object, s32 first, s32 second);

#pragma fp_contract on

void camera_kind6_setup(u8 *object, u8 *config)
{
    s32 rotation[3];
    float position[3];
    u8 *resource;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    camera_tracked_actor_pose(position, 0);
    *(float *)(object + 0xAC) = *(float *)(object + 0x0C);
    *(float *)(object + 0xB0) = position[1];
    *(float *)(object + 0xB4) = *(float *)(object + 0x14);

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x34) = lbl_80349058;
        }

        *(float *)(object + 0xB8) =
            (*(s16 *)(config + 2) & 0x40) ?
                *(float *)(config + 0x4C) : lbl_80349090;

        *(float *)(object + 0xBC) =
            (*(s16 *)(config + 2) & 0x80) ?
                *(float *)(config + 0x50) : lbl_80349078;

        if (*(s16 *)(config + 2) & 0x100) {
            *(float *)(object + 0xCC) = *(float *)(config + 0x54);
        } else {
            Vec3f800C48C4 *base = (Vec3f800C48C4 *)(object + 0x0C);
            Vec3f800C48C4 *offset = (Vec3f800C48C4 *)(object + 0x30);
            Vec3f800C48C4 *target = (Vec3f800C48C4 *)(object + 0x64);
            Vec3f800C48C4 delta;

            delta.x = (base->x + offset->x) - target->x;
            delta.y = (base->y + offset->y) - target->y;
            delta.z = (base->z + offset->z) - target->z;
            *(float *)(object + 0xCC) = math_signed_sqrt(
                delta.x * delta.x + delta.y * delta.y +
                delta.z * delta.z);
        }

        *(float *)(object + 0xD4) = *(float *)(object + 0xCC);

        if ((*(s16 *)(config + 2) & 0x20) == 0) {
            *(s32 *)(object + 0x70) = 0;
        }
        *(s32 *)(object + 0xD8) =
            (*(s16 *)(config + 2) & 0x200) ?
                *(u16 *)(config + 0x58) : 0;
    }

    camera_rotation_from_points(rotation, object + 0xAC, position);
    *(s32 *)(object + 0x74) = rotation[1] + *(s32 *)(object + 0xD8);
    rotation[0] = *(s32 *)(object + 0x70);

    rotation_length_vector(position, rotation, -*(float *)(object + 0xCC));

    *(float *)(object + 0x24) =
        *(float *)(object + 0xAC) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0xB0) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0xB4) + *(float *)(object + 0x38);

    *(float *)(object + 0x64) =
        *(float *)(object + 0x24) + position[0];
    *(float *)(object + 0x68) =
        *(float *)(object + 0x28) + position[1];
    *(float *)(object + 0x6C) =
        *(float *)(object + 0x2C) + position[2];

    *(float *)(object + 0x4C) = *(float *)(object + 0x64);
    *(float *)(object + 0x50) = *(float *)(object + 0x68);
    *(float *)(object + 0x54) = *(float *)(object + 0x6C);

    *(s32 *)(object + 0x40) = *(s32 *)(object + 0x70);
    *(s32 *)(object + 0x44) = *(s32 *)(object + 0x74);
    *(s32 *)(object + 0x48) = *(s32 *)(object + 0x78);

    camera_motion_state_init(object, (*(s16 *)(object + 2) & 1) ? 6 : 4, 6);
}
