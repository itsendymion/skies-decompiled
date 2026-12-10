typedef signed short s16;
typedef unsigned char u8;

extern const float lbl_80349058;
extern const float lbl_803490A0;
extern const float lbl_803490A4;
extern void camera_kind4_checked_point(void *output, void *object);
extern void camera_motion_state_init(void *object, int first, int second);

void camera_kind4_setup(u8 *object, u8 *config)
{
    u8 *resource;
    float output[3];

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x34) = lbl_80349058;
        }

        if (*(s16 *)(config + 2) & 0x800) {
            *(float *)(object + 0xCC) = *(float *)(config + 0x54);
            *(float *)(object + 0xD0) = *(float *)(config + 0x5C);
        } else {
            *(float *)(object + 0xCC) = lbl_803490A0;
            *(float *)(object + 0xD0) = lbl_803490A4;
        }

        if ((*(s16 *)(config + 2) & 0x1000) == 0) {
            *(s16 *)(object + 0xE6) = 8;
        } else {
            *(s16 *)(object + 0xE6) = *(s16 *)(config + 0x62);
        }
    }

    camera_kind4_checked_point(output, object);

    *(float *)(object + 0x4C) = output[0];
    *(float *)(object + 0x50) = output[1];
    *(float *)(object + 0x54) = output[2];

    camera_motion_state_init(object, (*(s16 *)(object + 2) & 1) ? 6 : 4, 6);
}
