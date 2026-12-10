typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern const float lbl_80349054;
extern const float lbl_80349058;
extern float lbl_80349078;
extern float lbl_8034907C;
extern float lbl_80349080;

extern s32 player_ground_yaw(void);
extern void rotation_length_vector(void *output, void *input, float angle);
extern void camera_motion_state_init(void *object, s32 first, s32 second);

void camera_kind8_setup(u8 *object, u8 *config) {
    u8 *resource;
    s32 value;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    *(float *)(object + 0xAC) = *(float *)(object + 0x0C);
    *(float *)(object + 0xB0) = *(float *)(object + 0x10);
    *(float *)(object + 0xB4) = *(float *)(object + 0x14);

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if (*(s16 *)(config + 2) & 0x40) {
            *(float *)(object + 0xB8) = *(float *)(config + 0x4C);
        } else {
            *(float *)(object + 0xB8) = lbl_80349078;
        }

        if (*(s16 *)(config + 2) & 0x80) {
            *(float *)(object + 0xBC) = *(float *)(config + 0x50);
        } else {
            *(float *)(object + 0xBC) = lbl_8034907C;
        }

        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x30) = lbl_80349054;
            *(float *)(object + 0x34) = lbl_80349058;
            *(float *)(object + 0x38) = lbl_80349054;
        }

        if (*(s16 *)(config + 2) & 0x20) {
            *(s32 *)(object + 0xD8) = *(s32 *)(object + 0x74);
        } else {
            *(s32 *)(object + 0x78) = 0;
            *(s32 *)(object + 0x70) = 0;
            *(s32 *)(object + 0xD8) = 0;
        }

        if (*(s16 *)(config + 2) & 0x100) {
            *(float *)(object + 0xCC) = *(float *)(config + 0x54);
        } else {
            *(float *)(object + 0xCC) = lbl_80349080;
        }
    }

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    value = player_ground_yaw();
    if (value >= 0) {
        *(s32 *)(object + 0x74) = value + *(s32 *)(object + 0xD8);
    }

    *(s32 *)(object + 0x40) = *(s32 *)(object + 0x70);
    *(s32 *)(object + 0x44) = *(s32 *)(object + 0x74);
    *(s32 *)(object + 0x48) = *(s32 *)(object + 0x78);

    rotation_length_vector(object + 0x4C,
                object + 0x40,
                -*(float *)(object + 0xCC));

    *(float *)(object + 0x4C) += *(float *)(object + 0x24);
    *(float *)(object + 0x50) += *(float *)(object + 0x28);
    *(float *)(object + 0x54) += *(float *)(object + 0x2C);

    camera_motion_state_init(object,
                (*(s16 *)(object + 2) & 1) ? 6 : 4,
                6);
}
