typedef unsigned char u8;

extern const float lbl_80349060;

extern void camera_gaze_point(void *output, void *object);
extern void camera_tracked_actor_pose(void *transform, void *result);
extern float math_signed_sqrt(double value);
extern void rotation_length_vector(void *output, void *input, float scale);

#pragma fp_contract on

void camera_kind10_update(u8 *object) {
    float second[3];
    float first[3];
    float delta_x;
    float delta_y;
    float delta_z;
    float angle;

    camera_gaze_point(first, object);
    camera_tracked_actor_pose(second, 0);

    delta_x = second[0] - first[0];
    delta_y = second[1] - first[1];
    delta_z = second[2] - first[2];

    *(float *)(object + 0x24) =
        *(float *)(object + 0x30) + first[0] +
        lbl_80349060 * delta_x;
    *(float *)(object + 0x28) =
        *(float *)(object + 0x34) + first[1] +
        lbl_80349060 * delta_y;
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x38) + first[2] +
        lbl_80349060 * delta_z;

    angle = math_signed_sqrt(delta_x * delta_x +
                       delta_y * delta_y +
                       delta_z * delta_z);
    angle *= *(float *)(object + 0xCC);
    if (*(float *)(object + 0xD0) > angle) {
        angle = *(float *)(object + 0xD0);
    }

    rotation_length_vector(second,
                object + 0x70,
                -angle);

    *(float *)(object + 0x4C) =
        *(float *)(object + 0x24) + second[0];
    *(float *)(object + 0x50) =
        *(float *)(object + 0x28) + second[1];
    *(float *)(object + 0x54) =
        *(float *)(object + 0x2C) + second[2];
}

#pragma fp_contract reset
