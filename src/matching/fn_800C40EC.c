typedef unsigned char u8;

extern void camera_tracked_actor_pose(void *transform, int mode);
extern void camera_follower_ease_toward(void *transform, void *offset);
extern int player_ground_yaw(void);
extern int angle_step_toward_scaled(int value, int current, int minimum, int maximum);
extern void rotation_length_vector(void *output, void *input, float angle);

void camera_kind8_update(u8 *object) {
    int value;

    camera_tracked_actor_pose(object + 0x0C, 0);
    camera_follower_ease_toward(object + 0x0C, object + 0xAC);

    *(float *)(object + 0x24) =
        *(float *)(object + 0xAC) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0xB0) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0xB4) + *(float *)(object + 0x38);

    value = player_ground_yaw();
    if (value >= 0) {
        *(int *)(object + 0x74) = value + *(int *)(object + 0xD8);
    }

    *(int *)(object + 0x44) =
        angle_step_toward_scaled(*(int *)(object + 0x74),
                    *(int *)(object + 0x44),
                    0x80,
                    0x400);

    rotation_length_vector(object + 0x4C,
                object + 0x40,
                -*(float *)(object + 0xCC));

    *(float *)(object + 0x4C) += *(float *)(object + 0x24);
    *(float *)(object + 0x50) += *(float *)(object + 0x28);
    *(float *)(object + 0x54) += *(float *)(object + 0x2C);
}
