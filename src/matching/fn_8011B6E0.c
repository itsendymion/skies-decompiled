typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct FadeWipeUpdateBoundsData {
    u32 flags_00;
    s32 width_04;
    u8 pad_08[4];
    s32 height_0C;
    u8 resource_10[0x18];
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    u8 pad_40[0x10];
    f32 field_50;
    f32 field_54;
    u8 pad_58[0x10];
    f32 field_68;
    f32 field_6C;
    u8 pad_70[0x10];
    f32 field_80;
    f32 field_84;
} FadeWipeUpdateBoundsData;

extern const f32 lbl_80349F3C;
extern const f32 lbl_80349F40;
extern const f32 lbl_80349F58;
extern void bspline_value_1d(void *resource, u32 mode, u32 channel, f32 *result, f32 frame);

void fade_wipe_update_bounds(FadeWipeUpdateBoundsData *data) {
    f32 ratio;
    f32 sample;
    f32 scale_x;
    f32 scale_y;

    ratio = (f32)data->width_04 / (f32)data->height_0C;
    if ((data->flags_00 & 0x200) != 0) {
        bspline_value_1d(data->resource_10, 4, 3, &sample, ratio);
        ratio = lbl_80349F58 * sample;
    }

    scale_x = lbl_80349F3C * ratio;
    scale_y = lbl_80349F40 * ratio;

    if ((data->flags_00 & 0x01000000) != 0) {
        data->field_28 = -scale_x;
        data->field_30 = lbl_80349F3C - scale_x;
    } else if ((data->flags_00 & 0x02000000) != 0) {
        data->field_28 = scale_x;
        data->field_30 = lbl_80349F3C + scale_x;
    }

    if ((data->flags_00 & 0x04000000) != 0) {
        data->field_2C = -scale_y;
        data->field_34 = lbl_80349F40 - scale_y;
    } else if ((data->flags_00 & 0x08000000) != 0) {
        data->field_2C = scale_y;
        data->field_34 = lbl_80349F40 + scale_y;
    }

    data->field_38 = data->field_50 = data->field_28;
    data->field_3C = data->field_6C = data->field_2C;
    data->field_68 = data->field_80 = data->field_30;
    data->field_54 = data->field_84 = data->field_34;
}
