typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct PlayerFloorTestDispatchObject {
    u8 pad_00[0x38];
    u8 field_38[0x24];
    u8 pad_5c[0xA8];
    u8 field_104[0x24];
    u8 pad_128[0x90];
    void *field_1b8;
} PlayerFloorTestDispatchObject;

extern u8 player_floor_probe_offsets[];
extern f32 player_stick_speed_scale;
extern const f32 lbl_80349E20;
extern const f32 lbl_80349E3C;
extern const f32 lbl_80349E50;
extern const f32 lbl_80349E54;
extern const f32 lbl_80349E58;
extern const f32 lbl_80349E5C;

extern void words_copy_block(void *dst, const void *src, s32 size);
extern s32 floor_probe_sample_points(s32 mode, void *position, void *data, void *owner);
extern s32 pose_find_free_spot_along_axis(s32 mode, void *position, void *owner, f32 arg3, f32 arg4);
extern s32 pose_find_free_spot_on_arc(void *position, void *origin, f32 arg2, f32 arg3, f32 arg4, void *owner);

s32 player_floor_test_dispatch(PlayerFloorTestDispatchObject *arg) {
    u8 snapshot[0x24];
    s32 mode;

    words_copy_block(snapshot, arg->field_38, 0x24);
    mode = floor_probe_sample_points(3, arg->field_38, player_floor_probe_offsets, arg->field_1b8);

    if (mode == 0) {
        return 1;
    }

    if (mode >= 3) {
        if (pose_find_free_spot_along_axis(2, arg->field_38, arg->field_1b8, player_stick_speed_scale,
                        lbl_80349E50) == 1) {
            return 1;
        }
    } else if (mode == 1) {
        if (pose_find_free_spot_on_arc(arg->field_104, arg->field_38, lbl_80349E54,
                        lbl_80349E58, lbl_80349E54, arg->field_1b8) == 1) {
            return 1;
        }
        if (pose_find_free_spot_along_axis(1, arg->field_38, arg->field_1b8, lbl_80349E20,
                        lbl_80349E50) == 1) {
            return 1;
        }
    } else if (mode == 2) {
        if (pose_find_free_spot_on_arc(arg->field_104, arg->field_38, lbl_80349E3C,
                        lbl_80349E5C, lbl_80349E3C, arg->field_1b8) == 1) {
            return 1;
        }
        if (pose_find_free_spot_along_axis(0, arg->field_38, arg->field_1b8, lbl_80349E20,
                        lbl_80349E50) == 1) {
            return 1;
        }
    }

    words_copy_block(arg->field_38, arg->field_104, 0x24);
    return 0;
}
