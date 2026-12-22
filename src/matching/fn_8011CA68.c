typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct ScreenEffectSnapshotParamsClock ScreenEffectSnapshotParamsClock;
typedef struct ScreenEffectSnapshotParamsClockHolder ScreenEffectSnapshotParamsClockHolder;
typedef struct ScreenEffectSnapshotParamsOwner ScreenEffectSnapshotParamsOwner;
typedef struct ScreenEffectSnapshotParamsData ScreenEffectSnapshotParamsData;

struct ScreenEffectSnapshotParamsClock {
    u8 pad_00[0x24];
    u32 frame_24;
    u32 frame_28;
    u32 count_2C;
    float scale_30;
    float scale_34;
    u32 flag_38;
    u32 flag_3C;
    u32 color_40;
    u32 color_44;
    u32 color_48;
    u32 color_4C;
    u32 flag_50;
    u32 value_54;
    u32 value_58;
    u32 flag_5C;
};

struct ScreenEffectSnapshotParamsClockHolder {
    u8 pad_00[0x10];
    ScreenEffectSnapshotParamsClock *clock_10;
};

struct ScreenEffectSnapshotParamsOwner {
    u8 pad_000[0x1C8];
    ScreenEffectSnapshotParamsClockHolder *clock_holder_1C8;
};

struct ScreenEffectSnapshotParamsData {
    u32 flags_00;
    u8 pad_04[0x08 - 0x04];
    u32 frame_08;
    s16 count_0C;
    s16 count_0E;
    u32 count_10;
    float scale_14;
    float scale_18;
    s16 value_1C;
    s16 value_1E;
    u32 color_20;
    void *field_24;
    void *field_28;
    u8 pad_2C[0x88 - 0x2C];
    u32 enabled_88;
    float value_8C;
};

extern float lbl_80349FB0;
extern const float lbl_80349FB4;
extern s16 snapshot_grid_sizes[];

void screen_effect_snapshot_params(ScreenEffectSnapshotParamsOwner *owner, ScreenEffectSnapshotParamsData *data)
{
    float one;
    ScreenEffectSnapshotParamsClock *clock;
    u8 value_4C;
    u8 value_40;
    u8 value_44;
    u8 value_48;

    one = lbl_80349FB0;
    data->frame_08 = owner->clock_holder_1C8->clock_10->frame_24;
    data->scale_14 = one / owner->clock_holder_1C8->clock_10->scale_30;
    data->scale_18 = one / owner->clock_holder_1C8->clock_10->scale_34;

    clock = owner->clock_holder_1C8->clock_10;
    value_4C = (u8)clock->color_4C;
    value_40 = (u8)clock->color_40;
    value_44 = (u8)clock->color_44;
    value_48 = (u8)clock->color_48;
    if (value_4C == 0xFF) {
        data->enabled_88 = 0;
    } else if (value_4C == 0) {
        data->enabled_88 = 0;
    } else {
        data->enabled_88 = 1;
    }
    data->color_20 = ((u32)value_40 << 24) | ((u32)value_44 << 16) |
                     ((u32)value_48 << 8) | value_4C;
    data->value_1C = (u16)owner->clock_holder_1C8->clock_10->value_54;
    data->value_1E = (s16)owner->clock_holder_1C8->clock_10->value_58;
    data->value_8C = lbl_80349FB4;
    data->count_0C = (s16)owner->clock_holder_1C8->clock_10->frame_28;
    data->count_0E = (s16)owner->clock_holder_1C8->clock_10->count_2C;

    if ((s16)data->count_0C > 10) {
        data->count_0C = 10;
    }
    data->count_0C = snapshot_grid_sizes[data->count_0C];
    if (data->count_0E > 9) {
        data->count_0E = 9;
    }
    data->count_0E = snapshot_grid_sizes[data->count_0E];
    data->count_10 = (data->count_0C * data->count_0E) << 1;
    data->flags_00 = 0;

    if (owner->clock_holder_1C8->clock_10->flag_38 != 0 &&
        data->count_0E == data->count_0C) {
        data->flags_00 |= 1;
    }
    if (owner->clock_holder_1C8->clock_10->flag_50 != 0) {
        data->flags_00 |= 2;
    }
    if (owner->clock_holder_1C8->clock_10->flag_3C != 0) {
        data->flags_00 |= 4;
    }
    if (owner->clock_holder_1C8->clock_10->flag_5C != 0) {
        data->flags_00 |= 8;
    }
    data->field_28 = 0;
    data->field_24 = 0;
}
