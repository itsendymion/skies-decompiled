typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern const float lbl_80349054;
extern const float lbl_80349058;
extern void camera_motion_state_init(void *object, s32 first, s32 second);

void camera_kind5_setup(u8 *object, u8 *config) {
    u8 *resource;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x30) = *(float *)(object + 0x38) =
                lbl_80349054;
            *(float *)(object + 0x34) = lbl_80349058;
        }
    }

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    *(float *)(object + 0x4C) = *(float *)(object + 0x64);
    *(float *)(object + 0x50) = *(float *)(object + 0x68);
    *(float *)(object + 0x54) = *(float *)(object + 0x6C);

    camera_motion_state_init(object, (*(s16 *)(object + 2) & 1) ? 6 : 4, 6);
}
