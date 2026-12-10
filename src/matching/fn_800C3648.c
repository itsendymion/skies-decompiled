typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern void *player_actor;
extern const float lbl_80349050;

extern s32 actor_has_script_target(void *object);
extern s32 camera_input_step(s32 mode);
extern void camera_tracked_actor_pose(void *transform, void *result);
extern s32 angle_difference_wrapped(s32 first, s32 second);
extern void rotation_length_vector(void *output, void *input, float angle);
extern s32 angle_ease_toward(s32 target, s32 current, float step);

void camera_kind11_update(u8 *object) {
    s32 derived[3];
    float rotated[3];
    float component;
    s32 difference;

    if ((*(s16 *)(object + 2) & 0x10) == 0) {
        if (actor_has_script_target(player_actor) == 0) {
            *(s32 *)(object + 0x10C) = camera_input_step(1);
        }
    }

    camera_tracked_actor_pose(object + 0x0C, derived);
    *(s32 *)(object + 0x3C) = derived[1] + 0x8000;

    component = *(float *)(object + 0x0C);
    *(float *)(object + 0x24) = component;
    *(float *)(object + 0xF0) = component;
    component =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x28) = component;
    *(float *)(object + 0xF4) = component;
    component = *(float *)(object + 0x14);
    *(float *)(object + 0x2C) = component;
    *(float *)(object + 0xF8) = component;

    if (*(s32 *)(object + 0x10C) != 0) {
        difference =
            angle_difference_wrapped(*(s32 *)(object + 0x74),
                        *(s32 *)(object + 0x44));
        if (difference < 0) {
            difference = (s32)(0U - (u32)difference);
        }

        if (difference < 0x1000) {
            if (*(s32 *)(object + 0x10C) == 0x10000) {
                *(s32 *)(object + 0x10C) =
                    angle_difference_wrapped(*(s32 *)(object + 0x3C),
                                *(s32 *)(object + 0x74));
                if (*(s32 *)(object + 0x10C) > 0x200) {
                    *(s32 *)(object + 0x10C) = 0x200;
                } else if (*(s32 *)(object + 0x10C) < -0x200) {
                    *(s32 *)(object + 0x10C) = -0x200;
                }
            }
            *(s32 *)(object + 0x74) += *(s32 *)(object + 0x10C);
        }
        *(s32 *)(object + 0x10C) = 0;
    }

    rotation_length_vector(rotated,
                object + 0x70,
                -*(float *)(object + 0xD0));
    *(float *)(object + 0x64) =
        *(float *)(object + 0xF0) + rotated[0];
    *(float *)(object + 0x68) =
        *(float *)(object + 0xF4) + rotated[1];
    *(float *)(object + 0x6C) =
        *(float *)(object + 0xF8) + rotated[2];

    *(s32 *)(object + 0x40) =
        angle_ease_toward(*(s32 *)(object + 0x70),
                    *(s32 *)(object + 0x40),
                    lbl_80349050);
    *(s32 *)(object + 0x44) =
        angle_ease_toward(*(s32 *)(object + 0x74),
                    *(s32 *)(object + 0x44),
                    lbl_80349050);

    rotation_length_vector(rotated,
                object + 0x40,
                -*(float *)(object + 0xD0));
    *(float *)(object + 0x4C) =
        *(float *)(object + 0xF0) + rotated[0];
    *(float *)(object + 0x50) =
        *(float *)(object + 0xF4) + rotated[1];
    *(float *)(object + 0x54) =
        *(float *)(object + 0xF8) + rotated[2];
}
