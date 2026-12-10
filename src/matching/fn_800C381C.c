typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

extern const float lbl_80349054;
extern const float lbl_80349058;
extern const float lbl_8034905C;

extern void camera_rotation_from_points(s32 rotation[3], Vec3f *first, Vec3f *second);
extern float camera_points_distance(Vec3f *first, Vec3f *second);
extern void camera_reference_copy(void *vector, void *rotation);
extern void camera_motion_state_init(void *object, s32 first, s32 second);

void camera_kind11_setup(u8 *object, u8 *config)
{
    Vec3f position;
    s32 rotation[3];
    float scalar;
    u8 *resource;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    *(s32 *)(object + 0x10C) = 0;
    *(s16 *)(object + 2) &= ~0x20;

    position.x = *(float *)(object + 0x0C);
    position.y = *(float *)(object + 0x10) + *(float *)(object + 0x34);
    position.z = *(float *)(object + 0x14);

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x38) = lbl_80349054;
            *(float *)(object + 0x30) = lbl_80349054;
            *(float *)(object + 0x34) = lbl_80349058;
        }
        *(s32 *)(object + 0x78) = 0;

        if ((*(s16 *)(config + 2) & 0x800) != 0) {
            scalar = *(float *)(config + 0x5C);
        } else {
            scalar = lbl_8034905C;
        }
        *(float *)(object + 0xD0) = scalar;

        camera_reference_copy(object + 0x4C, object + 0x40);

        position.x = *(float *)(object + 0x0C);
        position.y = *(float *)(object + 0x10) + *(float *)(object + 0x34);
        position.z = *(float *)(object + 0x14);

        if ((*(s16 *)(config + 2) & 0x10) != 0) {
            *(float *)(object + 0x64) = position.x + *(float *)(object + 0x58);
            *(float *)(object + 0x68) =
                *(float *)(object + 0x10) + *(float *)(object + 0x5C);
            *(float *)(object + 0x6C) =
                *(float *)(object + 0x14) + *(float *)(object + 0x60);
            *(s16 *)(config + 2) &= ~0x10;
            *(s16 *)(config + 2) |= 8;
        }

        if ((*(s16 *)(config + 2) & 8) != 0) {
            camera_rotation_from_points(rotation, &position, (Vec3f *)(object + 0x64));
            if ((*(s16 *)(config + 2) & 0x800) == 0) {
                *(float *)(object + 0xD0) =
                    camera_points_distance(&position, (Vec3f *)(object + 0x64));
            }
        } else {
            camera_rotation_from_points(rotation, &position, (Vec3f *)(object + 0x4C));
        }

        if ((*(s16 *)(config + 2) & 0x20) == 0) {
            *(s32 *)(object + 0x70) = rotation[0];
            *(s32 *)(object + 0x74) = rotation[1];
        } else {
            *(s32 *)(object + 0x74) = rotation[1];
        }
    }

    *(float *)(object + 0xF0) = position.x;
    *(float *)(object + 0xF4) = position.y;
    *(float *)(object + 0xF8) = position.z;
    *(float *)(object + 0xCC) = *(float *)(object + 0xD4) =
        *(float *)(object + 0xD0);
    *(float *)(object + 0x4C) = *(float *)(object + 0x64);
    *(float *)(object + 0x50) = *(float *)(object + 0x68);
    *(float *)(object + 0x54) = *(float *)(object + 0x6C);
    *(s32 *)(object + 0x40) = *(s32 *)(object + 0x70);
    *(s32 *)(object + 0x44) = *(s32 *)(object + 0x74);
    *(s32 *)(object + 0x48) = *(s32 *)(object + 0x78);

    camera_motion_state_init(object, (*(s16 *)(object + 2) & 1) != 0 ? 6 : 4, 6);
}
