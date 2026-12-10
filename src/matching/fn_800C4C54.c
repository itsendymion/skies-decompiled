typedef signed int s32;
typedef unsigned char u8;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern const float lbl_80349094;

extern s32 camera_node_can_stand(Vec3 *position, void *path);
extern s32 angle_yaw_of_xz(float x, float z);
extern void rotation_length_vector(Vec3 *output, const s32 rotation[3], float scale);

void camera_kind4_checked_point(Vec3 *output, u8 *object)
{
    Vec3 direction;
    s32 rotation[3];
    s32 sample;

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    *(float *)(object + 0x64) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x58);
    *(float *)(object + 0x68) =
        *(float *)(object + 0x10) + *(float *)(object + 0x5C);
    *(float *)(object + 0x6C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x60);

    if (camera_node_can_stand((Vec3 *)(object + 0x64), *(void **)(object + 0x128))) {
        output->x = *(float *)(object + 0x64);
        output->y = *(float *)(object + 0x68);
        output->z = *(float *)(object + 0x6C);
        return;
    }

    output->x = *(float *)(object + 0x64) -
                *(float *)(object + 0xA0) * *(float *)(object + 0xD0);
    output->y = *(float *)(object + 0x68) -
                *(float *)(object + 0xA4) * *(float *)(object + 0xD0);
    output->z = *(float *)(object + 0x6C) -
                *(float *)(object + 0xA8) * *(float *)(object + 0xD0);

    if (camera_node_can_stand(output, *(void **)(object + 0x128))) {
        return;
    }

    rotation[1] = angle_yaw_of_xz(*(float *)(object + 0x58),
                              *(float *)(object + 0x60));
    rotation[1] += 0x4000;
    rotation[2] = 0;
    rotation[0] = 0;
    rotation_length_vector(&direction, rotation,
                *(float *)(object + 0xCC) / lbl_80349094);

    sample = 1;
    while (1) {
        output->x = direction.x * (float)sample + *(float *)(object + 0x64);
        output->y = direction.y * (float)sample + *(float *)(object + 0x68);
        output->z = direction.z * (float)sample + *(float *)(object + 0x6C);
        if (camera_node_can_stand(output, *(void **)(object + 0x128))) {
            break;
        }

        output->x = *(float *)(object + 0x64) - direction.x * (float)sample;
        output->y = *(float *)(object + 0x68) - direction.y * (float)sample;
        output->z = *(float *)(object + 0x6C) - direction.z * (float)sample;
        if (camera_node_can_stand(output, *(void **)(object + 0x128))) {
            break;
        }

        sample += 1;
        if (!(*(signed short *)(object + 0xE6) < sample)) {
            continue;
        }
        break;
    }

    if (sample == *(signed short *)(object + 0xE6) + 1) {
        output->x = *(float *)(object + 0x64) +
                    *(float *)(object + 0xA0) * *(float *)(object + 0xD0);
        output->y = *(float *)(object + 0x68) +
                    *(float *)(object + 0xA4) * *(float *)(object + 0xD0);
        output->z = *(float *)(object + 0x6C) +
                    *(float *)(object + 0xA8) * *(float *)(object + 0xD0);
    }
}
