typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern const float lbl_80349054;
extern const float lbl_80349060;
extern const float lbl_80349064;

extern float render_math_angle_function(s32 value);
extern void camera_motion_state_init(void *object, s32 first, s32 second);

void camera_kind10_setup(u8 *object, u8 *config) {
    u8 *resource;
    s32 value;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if ((*(s16 *)(config + 2) & 0x20) == 0) {
            *(s32 *)(object + 0x70) =
                *(s32 *)(object + 0x74) =
                    *(s32 *)(object + 0x78) = 0;
        }

        if ((*(s16 *)(config + 2) & 4) == 0) {
            *(float *)(object + 0x30) =
                *(float *)(object + 0x34) =
                    *(float *)(object + 0x38) = lbl_80349054;
        }

        if (*(s16 *)(config + 2) & 0x1000) {
            *(s32 *)(object + 0xEC) = 0;
            *(s32 *)(object + 0xE8) = *(u16 *)(config + 0x60);
            *(float *)(object + 0xCC) = *(float *)(config + 0x54);
            *(float *)(object + 0xD0) = *(float *)(config + 0x5C);
        }

        value = (s32)(*(float *)(object + 0x158) *
                      lbl_80349060 *
                      lbl_80349064);
        *(float *)(object + 0xCC) =
            lbl_80349060 / render_math_angle_function(value) /
            *(float *)(object + 0xCC);
    }

    *(s32 *)(object + 0x40) = *(s32 *)(object + 0x70);
    *(s32 *)(object + 0x44) = *(s32 *)(object + 0x74);
    *(s32 *)(object + 0x48) = *(s32 *)(object + 0x78);

    camera_motion_state_init(object,
                (*(s16 *)(object + 2) & 1) ? 6 : 4,
                6);
}
