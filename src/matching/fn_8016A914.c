typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct PanelValueFadeByTimeGlobal {
    u8 pad_00[0x3c];
    f32 value_3c;
} PanelValueFadeByTimeGlobal;

typedef struct PanelValueFadeByTimeRange {
    u8 pad_00[0x40];
    f32 field_40;
    f32 field_44;
    f32 field_48;
    f32 field_4c;
} PanelValueFadeByTimeRange;

extern PanelValueFadeByTimeGlobal *player_actor;
extern f32 lbl_8034ABA0;
extern s32 fn_8025A1A4(f32 value);

s32 panel_value_fade_by_time(s32 value, u32 target, PanelValueFadeByTimeRange *range) {
    f32 current;

    if (player_actor == 0) {
        return 0;
    }

    current = lbl_8034ABA0 +
              (player_actor->value_3c - (f32)value);
    if (current < range->field_4c) {
        return 0;
    }
    if (current > range->field_40) {
        return 0;
    }
    if (current < range->field_48) {
        return fn_8025A1A4(
            (current - range->field_4c) /
            (range->field_48 - range->field_4c) *
            (f32)target);
    }
    if (current > range->field_44) {
        return fn_8025A1A4(
            (current - range->field_40) /
            (range->field_44 - range->field_40) *
            (f32)target);
    }
    return target;
}
