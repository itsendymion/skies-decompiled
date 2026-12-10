typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern const float lbl_80349054;
extern const float lbl_803490B0;

extern float player_variant_camera_value(void);
extern void camera_tracked_actor_pose(void *position, void *rotation);
extern void camera_motion_state_init(void *object, int first, int second);

void camera_kind2_setup(u8 *object, u8 *config)
{
    u8 *resource;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    if ((*(s16 *)(object + 2) & 4) == 0) {
        if (*(s16 *)(config + 2) & 0x1000) {
            *(s32 *)(object + 0xEC) = 0;
            *(s32 *)(object + 0xE8) = *(u16 *)(config + 0x60);
            *(float *)(object + 0x38) = lbl_80349054;
            *(float *)(object + 0x30) = lbl_80349054;
            *(float *)(object + 0x34) = *(float *)(config + 0x64);
        }

        if ((*(s16 *)(config + 2) & 0x10) == 0) {
            *(float *)(object + 0x60) = lbl_80349054;
            *(float *)(object + 0x58) = lbl_80349054;
            *(float *)(object + 0x5C) = player_variant_camera_value() - lbl_803490B0;
        }

        if ((*(s16 *)(config + 2) & 8) == 0) {
            camera_tracked_actor_pose(object + 0x64, 0);
        }
    }

    *(float *)(object + 0x4C) =
        *(float *)(object + 0x64) += *(float *)(object + 0x58);
    *(float *)(object + 0x50) =
        *(float *)(object + 0x68) += *(float *)(object + 0x5C);
    *(float *)(object + 0x54) =
        *(float *)(object + 0x6C) += *(float *)(object + 0x60);

    camera_motion_state_init(object, (*(s16 *)(object + 2) & 1) ? 6 : 4, 6);
}
