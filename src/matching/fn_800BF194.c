/* Rebuild an owner's runtime state from its configuration. */
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Config {
    u8 pad_000[0x4C];
    u32 field_4C;
    u32 color_50;
    u32 color_54;
    u32 color_58;
    u32 color_5C;
    u32 mode_60;
    u32 type_64;
    u8 pad_068[0x04];
    f32 scale_6C;
    u8 pad_070[0x0C];
    u32 count_7C;
    u8 pad_080[0x04];
    f32 owner_scale_84;
    f32 value_88;
    f32 value_8C;
    f32 value_90;
    f32 value_94;
    f32 angle_98;
    f32 angle_9C;
    s32 angle_A0;
    s32 field_A4;
    u32 short_A8;
    u32 short_AC;
    u32 short_B0;
    u8 pad_B4[0x04];
    u32 range_B8;
    u32 short_BC;
    u8 pad_C0[0x04];
    f32 rate_C4;
    u8 pad_C8[0x08];
    f32 angle_D0;
    u32 flag_D4;
    u32 limit_D8;
    u8 path_DC[1];
} Config;

typedef struct ConfigHolder {
    u8 pad_00[0x10];
    Config *config_10;
} ConfigHolder;

typedef struct Owner {
    u8 pad_000[0x20];
    f32 color_20;
    f32 color_24;
    f32 color_28;
    u32 field_2C;
    u8 pad_030[0x20];
    f32 angle_50;
    f32 angle_54;
    u8 pad_058[0x8C];
    void *field_E4;
    u8 pad_E8[0x18];
    void *resource_100;
    u8 pad_104[0x72];
    s16 mode_176;
    u8 pad_178[0x50];
    ConfigHolder *holder_1C8;
    u8 pad_1CC[0x36];
    s16 short_202;
    u8 pad_204[0x28];
    u16 node_count_22C;
    u8 pad_22E[0x08];
    s16 chosen_236;
    u8 pad_238[0x20];
    f32 owner_scale_258;
    void *nodes_25C;
    u8 pad_260[0x04];
    void *table_264;
} Owner;

typedef struct RuntimeData {
    u32 flags_00;
    f32 value_04;
    f32 value_08;
    s32 angle_0C;
    s32 angle_10;
    s16 short_14;
    s16 short_16;
    s16 short_18;
    s16 type_1A;
    f32 step_1C;
    f32 step_20;
    f32 rate_24;
    s32 resource_28;
    void *path_2C;
    f32 sin_30;
    f32 cos_34;
    s32 angle_38;
    f32 alpha_3C;
    u8 pad_40[0x0A];
    s16 field_4A;
    s32 mode_4C;
    s32 has_color_50;
    u8 pad_54;
    u8 color_55;
    u8 color_56;
    u8 color_57;
    s16 field_58;
    s16 field_5A;
    void *owner_resource_5C;
    u8 payload_60[0x24];
    u32 owner_field_84;
    u8 pad_88[0x24];
    f32 value_AC;
    f32 value_B0;
    s32 angle_B4;
    s16 cursor_B8;
    s16 cursor_limit_BA;
    s32 cursor_state_BC;
    u8 pad_C0[0x40];
    f32 random_100;
} RuntimeData;

#ifdef __cplusplus
extern "C" {
#endif

__declspec(section ".sdata2") extern const f32 lbl_80348F7C;
__declspec(section ".sdata2") extern const f32 lbl_80348F80;
__declspec(section ".sdata2") extern const f32 lbl_80348F70;
__declspec(section ".sdata2") extern const f32 lbl_80348F88;
__declspec(section ".sdata2") extern const f64 lbl_80348FA0;
__declspec(section ".sdata2") extern const f64 lbl_80348FB0;
__declspec(section ".sdata2") extern const f32 lbl_80348FD8;
__declspec(section ".sdata2") extern const f32 lbl_80348FD0;
__declspec(section ".sdata2") extern const f64 lbl_80348FE0;
__declspec(section ".sdata2") extern const f32 lbl_80348FE8;

extern void arena_free_list0(void *);
extern void draw_context_init_default(void *);
extern void effect_blend_mode_apply(void *, u32, u8 *);
extern f32 byte_offset_from_255_scaled(u8);
extern void *arena_allocate_counted_list0(s32, s32);
extern f32 angle_cosine_16bit(s32);
extern f32 angle_sine_16bit(s32);
extern s32 effect_param_pairs_count(Owner *, s32);
extern s16 pair_table_second_word(void *, s32, s32);
extern f64 fn_802629F0(f64, f64);
extern f32 math_signed_sqrt(double);
extern void *model_chunk_skip_known_header(void *);
extern f32 model_extent_scaled(s32, void *, f32 *);
extern f64 fn_8026216C(f64);
extern void *slot_list_allocate(s32);

typedef enum EmitterRebuildStateBool {
    BOOL_800BF194_FALSE,
    BOOL_800BF194_TRUE
} EmitterRebuildStateBool;

static inline s32 is_nonzero(f32 value) {
    return value != lbl_80348F80;
}

static inline EmitterRebuildStateBool logical_not(s32 value) {
    return !value;
}

void emitter_rebuild_state(Owner *owner, RuntimeData *data) {
    Config *config = owner->holder_1C8->config_10;
    u8 alpha;
    f32 node_scale;
    s32 angle;
    f32 range;
    f32 divisor;
    f32 upper;
    f32 selected;
    s16 base_value;
    u8 first_color;
    s32 second_color;
    u8 third_color;
    s32 config_angle;
    s32 enable_randomized_angle;

    if (owner->nodes_25C != 0) {
        arena_free_list0(owner->nodes_25C);
        owner->nodes_25C = 0;
    }

    draw_context_init_default(data->payload_60);
    effect_blend_mode_apply(data->payload_60, config->color_50, &alpha);
    first_color = config->color_54;
    data->color_55 = first_color;
    second_color = (u8)config->color_58;
    data->color_56 = second_color;
    third_color = config->color_5C;
    data->color_57 = third_color;
    if (data->color_55 == 0 && data->color_56 == 0 &&
        data->color_57 == 0) {
        data->has_color_50 = 0;
    } else {
        data->has_color_50 = 1;
    }

    owner->color_20 = byte_offset_from_255_scaled((u8)first_color);
    owner->color_24 = byte_offset_from_255_scaled((u8)second_color);
    owner->color_28 = byte_offset_from_255_scaled((u8)third_color);
    if (lbl_80348F7C == owner->color_20 &&
        lbl_80348F7C == owner->color_24 &&
        lbl_80348F7C == owner->color_28) {
        owner->color_28 = lbl_80348F80;
        owner->color_24 = lbl_80348F80;
        owner->color_20 = lbl_80348F80;
    }

    if (config->mode_60 != 0) {
        owner->mode_176 = 0;
    } else {
        owner->mode_176 = 3;
    }
    data->type_1A = config->type_64;
    if (logical_not(is_nonzero(config->scale_6C)) != BOOL_800BF194_FALSE) {
        node_scale = lbl_80348FD8;
    } else {
        node_scale = config->scale_6C;
    }
    owner->node_count_22C = config->count_7C;
    if (owner->node_count_22C != 0) {
        owner->nodes_25C = arena_allocate_counted_list0(1, owner->node_count_22C * 0x18);
    } else {
        owner->nodes_25C = 0;
    }
    if (owner->nodes_25C == 0) {
        return;
    }

    ((f32 *)owner->nodes_25C)[5] = node_scale;
    owner->owner_scale_258 = config->owner_scale_84;
    data->value_AC = config->value_88;
    data->value_04 = config->value_8C;
    data->value_B0 = config->value_90;
    data->value_08 = config->value_94;
    data->angle_B4 = (s32)(lbl_80348F88 * config->angle_98);
    data->angle_0C = (s32)(lbl_80348F88 * config->angle_9C);
    config_angle = config->angle_A0;
    data->angle_10 = (s32)(lbl_80348F88 * -(f32)config_angle);
    data->short_14 = config->short_A8;
    data->short_16 = config->short_AC;
    data->short_18 = config->short_B0;
    data->step_1C = data->short_14 == 0
                        ? lbl_80348F70
                        : lbl_80348F70 / (f32)data->short_14;
    data->step_20 = data->short_18 == 0
                        ? lbl_80348F70
                        : lbl_80348F70 / (f32)data->short_18;
    data->rate_24 = config->rate_C4;
    if (data->rate_24 == lbl_80348F80) {
        data->rate_24 = lbl_80348F70;
    }
    data->angle_38 = (s32)(lbl_80348F88 * config->angle_D0);
    if (config->flag_D4 != 0) {
        data->flags_00 |= 1;
    }

    angle = (s32)(lbl_80348F88 * (f32)config_angle);
    data->sin_30 = angle_cosine_16bit(angle);
    data->cos_34 = angle_sine_16bit(angle);
    data->path_2C = config->path_DC;
    data->resource_28 = effect_param_pairs_count(owner, 0x36);
    data->cursor_state_BC = 0;
    data->cursor_B8 = 0;
    data->cursor_limit_BA =
        pair_table_second_word(data->path_2C, data->cursor_state_BC, data->resource_28);
    if (data->resource_28 >= 1) {
        data->flags_00 |= 4;
    }

    data->field_5A = 0;
    data->field_58 = 0;
    data->owner_resource_5C = owner->resource_100;
    data->field_4A = 0;
    config = owner->holder_1C8->config_10;
    data->alpha_3C = lbl_80348FD0 * (f32)alpha;
    data->owner_field_84 = owner->field_2C;
    if (config->color_50 == 3) {
        data->mode_4C = 1;
    } else {
        data->mode_4C = 0;
    }
    enable_randomized_angle = 0;
    if (owner->holder_1C8->config_10->field_4C == 0 ||
        (owner->holder_1C8->config_10->field_4C != 0 &&
         owner->field_E4 == 0)) {
        enable_randomized_angle = 1;
    }
    if (enable_randomized_angle != 0) {
        data->flags_00 |= 2;
    }

    if ((data->flags_00 & 2) != 0) {
        f32 first = (f32)fn_802629F0(owner->angle_54, lbl_80348FE0);
        f32 second = (f32)fn_802629F0(owner->angle_50, lbl_80348FE0);
        data->random_100 = math_signed_sqrt(second + first);
    } else {
        data->random_100 =
            model_extent_scaled(7, model_chunk_skip_known_header(owner->field_E4), &owner->angle_50);
    }

    owner->short_202 = config->short_BC;
    base_value = (s16)config->field_A4;
    divisor = (f32)config->range_B8;
    if ((s32)divisor <= 0) {
        divisor = lbl_80348F70;
    }
    range = lbl_80348F70 / divisor;
    if (config->limit_D8 != 0) {
        f32 bounded_upper;
        if ((u32)data->short_16 > config->limit_D8) {
            bounded_upper = (f32)config->limit_D8;
        } else {
            bounded_upper = (f32)data->short_16;
        }
        upper = bounded_upper;
    } else {
        upper = (f32)data->short_16;
    }
    selected = (f32)(owner->node_count_22C + 1);
    angle =
        (s32)(lbl_80348F70 +
              (f32)fn_8026216C(
                  selected *
                  (lbl_80348FE8 + ((f32)base_value + upper)) * range));
    if (angle < owner->node_count_22C) {
        angle = owner->node_count_22C;
    }
    owner->table_264 = slot_list_allocate(angle);
    owner->chosen_236 = angle;
}

#ifdef __cplusplus
}
#endif
