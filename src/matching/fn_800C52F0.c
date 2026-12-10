typedef unsigned char u8;

extern void camera_gaze_point(void *output, void *object);
extern float math_signed_sqrt(double value);
extern const float lbl_803490A8;
extern const float lbl_803490AC;

#pragma fp_contract on

void camera_kind2_update(u8 *object)
{
    float delta_x;
    float delta_y;
    float delta_z;
    float distance_squared;
    float distance;
    float factor;

    camera_gaze_point(object + 0x0C, object);

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    delta_y = *(float *)(object + 0x68) - *(float *)(object + 0x28);
    delta_x = *(float *)(object + 0x64) - *(float *)(object + 0x24);
    delta_z = *(float *)(object + 0x6C) - *(float *)(object + 0x2C);

    distance_squared = delta_y * delta_y;
    distance_squared = delta_x * delta_x + distance_squared;
    distance_squared = delta_z * delta_z + distance_squared;

    if (lbl_803490A8 > distance_squared) {
        distance = math_signed_sqrt(distance_squared);
        factor = (lbl_803490AC - distance) / distance;

        *(float *)(object + 0x4C) =
            delta_x * factor + *(float *)(object + 0x64);
        *(float *)(object + 0x50) =
            delta_y * factor + *(float *)(object + 0x68);
        *(float *)(object + 0x54) =
            delta_z * factor + *(float *)(object + 0x6C);
    } else {
        *(float *)(object + 0x4C) = *(float *)(object + 0x64);
        *(float *)(object + 0x50) = *(float *)(object + 0x68);
        *(float *)(object + 0x54) = *(float *)(object + 0x6C);
    }
}

#pragma fp_contract reset
