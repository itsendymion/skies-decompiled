typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct PutmodelExFillPoseRanges {
    s32 count_00;
    s32 rows_04;
    s32 columns_08;
    s32 extra_0C;
    u32 flag_10;
    s32 range_14;
    s32 range_18;
    s32 range_1C;
    s32 range_20;
    s32 range_24;
    s32 range_28;
    s32 range_2C;
    s32 range_30;
    f32 gate_34;
    Vec3 delta_38;
    s32 value_44;
    s32 value_48;
    s32 value_4C;
    Vec3 add_50;
    Vec3 add_5C;
    s32 sound_a_68;
    s32 sound_b_6C;
} PutmodelExFillPoseRanges;

typedef struct PutmodelExFillPoseConfig {
    u8 pad_000[0x20];
    u32 count_020;
    u8 pad_024[0x28];
    u32 mode_04C;
    u8 pad_050[0x10];
    u32 flag_060;
    u32 flag_064;
    u32 flag_068;
    u32 flag_06C;
    u32 flag_070;
    f32 motion_074;
    PutmodelExFillPoseRanges ranges_078;
    u8 pad_0E8[0x208];
    s32 extra_2F0;
    s32 extra_2F4;
    s32 extra_2F8;
    s32 extra_2FC;
    s32 extra_300;
    f32 extra_304;
    f32 extra_308;
    s32 color_30C;
    s32 color_310;
    s32 color_314;
} PutmodelExFillPoseConfig;

typedef struct PutmodelExFillPoseResource {
    u8 pad_00[0x10];
    PutmodelExFillPoseConfig *config_10;
} PutmodelExFillPoseResource;

typedef struct PutmodelExFillPoseOwner {
    u8 pad_000[0x50];
    Vec3 position_50;
    u8 pad_05C[0x88];
    u32 field_0E4;
    u32 field_0E8;
    u8 pad_0EC[0x30];
    Vec3 speed_11C;
    u8 pad_128[0x68];
    f32 resource_motion_190;
    u8 pad_194[0x34];
    PutmodelExFillPoseResource *resource_1C8;
    u8 pad_1CC[0x38];
    s16 sound_a_204;
    s16 sound_b_206;
} PutmodelExFillPoseOwner;

typedef struct PutmodelExFillPoseFrame {
    u32 flags;
    s32 value_04;
    s32 value_08;
    u8 pad_0C[0x0C];
    f32 gate_18;
    u8 pad_1C[0x74];
    u8 render_90[0x28];
    Vec3 delta_B8;
    s16 range_C4;
    s16 range_C6;
    s32 value_C8;
    s32 value_CC;
    s32 value_D0;
    s16 range_D4;
    s16 range_D6;
    Vec3 add_D8;
    s16 range_E4;
    s16 range_E6;
    Vec3 add_E8;
    s16 range_F4;
    s16 range_F6;
    s8 count_F8;
    u8 pad_F9;
    s16 range_FA;
    s16 rows_FC;
    s16 range_FE;
    s16 range_100;
    s16 range_102;
    f32 step_104;
    f32 step_108;
    s16 extra_10C;
    s16 extra_10E;
    s16 extra_110;
    s16 extra_112;
    s16 extra_114;
    s16 extra_116;
    u8 alpha_118;
    s8 red_119;
    s8 green_11A;
    s8 blue_11B;
    f32 extra_11C;
    f32 scale_120;
} PutmodelExFillPoseFrame;

extern const f32 lbl_80348F70;
extern const f32 lbl_80348F74;
extern const f32 lbl_80348F7C;
extern const f32 lbl_80348F80;
extern const f64 lbl_80348F98;
extern const f32 lbl_80348FB8;
extern const f32 lbl_80348FBC;

extern void effect_object_param_flags(PutmodelExFillPoseOwner *owner);
extern void draw_context_init_default(void *render);
extern void putmodel_ex_params_from_settings(PutmodelExFillPoseOwner *owner, PutmodelExFillPoseFrame *frame);
extern s32 effect_param_pairs_count(PutmodelExFillPoseOwner *owner, s32 kind);
extern s32 effect_parameter_address(PutmodelExFillPoseOwner *owner, s32 kind);


void putmodel_ex_fill_pose(PutmodelExFillPoseOwner *owner, PutmodelExFillPoseFrame *frame)
{
    PutmodelExFillPoseConfig *config = owner->resource_1C8->config_10;
    PutmodelExFillPoseRanges *ranges;
    s32 idle;

    frame->flags = 0;
    effect_object_param_flags(owner);
    idle = 0;
    owner->speed_11C = owner->position_50;
    if (owner->resource_1C8->config_10->mode_04C == 0 ||
        (owner->resource_1C8->config_10->mode_04C == 1 && owner->field_0E4 == 0)) {
        idle = 1;
    }
    if (idle) {
        frame->flags |= 4;
    }
    draw_context_init_default(frame->render_90);
    putmodel_ex_params_from_settings(owner, frame);
    if (config->flag_060 != 0) {
        frame->flags |= 0x100;
    }
    if (config->flag_064 != 0) {
        frame->flags |= 0x800;
    }
    if (config->flag_068 != 0) {
        frame->count_F8 = 1;
    } else if (config->count_020 != 0) {
        frame->count_F8 = config->count_020 + 1;
    } else {
        frame->count_F8 = 0;
    }
    if (config->flag_06C != 0) {
        frame->flags |= 2;
    }
    frame->value_04 = effect_param_pairs_count(owner, 0x3B);
    frame->value_08 = effect_parameter_address(owner, 0x3B);
    if (owner->field_0E8 != 0) {
        if (config->flag_070 != 0) {
            frame->flags |= 0x200;
        }
        owner->resource_motion_190 = config->motion_074;
        ranges = &config->ranges_078;
    } else {
        ranges = &config->ranges_078;
    }
    frame->rows_FC = ranges->count_00;
    frame->range_100 = ranges->rows_04 + 1;
    frame->range_102 = ranges->columns_08;
    frame->range_FE = ranges->extra_0C;
    frame->range_FA = frame->range_FE + frame->range_102;
    frame->range_102++;
    frame->range_FE++;
    frame->step_104 = lbl_80348F70 / (f32)frame->range_100;
    frame->step_108 = lbl_80348F7C / (f32)frame->range_102;
    if (ranges->flag_10 != 0) {
        frame->flags |= 0x400;
    }
    frame->range_C4 = ranges->range_14;
    frame->range_C6 = ranges->range_18;
    frame->range_E4 = ranges->range_1C;
    frame->range_E6 = ranges->range_20 + 1;
    frame->range_F4 = ranges->range_24;
    frame->range_F6 = ranges->range_28 + 1;
    frame->range_D4 = ranges->range_2C;
    frame->range_D6 = ranges->range_30;
    frame->gate_18 = __fabs(ranges->gate_34);
    if (frame->gate_18 < lbl_80348F74) {
        frame->gate_18 = lbl_80348F80;
    }
    frame->delta_B8.x = ranges->delta_38.x;
    frame->delta_B8.y = ranges->delta_38.y;
    frame->delta_B8.z = ranges->delta_38.z;
    if (__fabs(frame->delta_B8.x) >= lbl_80348F98 || __fabs(frame->delta_B8.y) >= lbl_80348F98 ||
        __fabs(frame->delta_B8.z) >= lbl_80348F98) {
        frame->flags |= 8;
    }
    frame->value_C8 = ranges->value_44;
    frame->value_CC = ranges->value_48;
    frame->value_D0 = ranges->value_4C;
    if (frame->value_D0 != 0 || frame->value_CC != 0 || frame->value_C8 != 0) {
        frame->flags |= 0x10;
    }
    frame->add_D8.x = ranges->add_50.x;
    frame->add_D8.y = ranges->add_50.y;
    frame->add_D8.z = ranges->add_50.z;
    if (__fabs(frame->add_D8.x) >= lbl_80348F98 || __fabs(frame->add_D8.y) >= lbl_80348F98 ||
        __fabs(frame->add_D8.z) >= lbl_80348F98) {
        frame->flags |= 0x20;
    }
    frame->add_E8.x = ranges->add_5C.x;
    frame->add_E8.y = ranges->add_5C.y;
    frame->add_E8.z = ranges->add_5C.z;
    if (__fabs(frame->add_E8.x) >= lbl_80348F98 || __fabs(frame->add_E8.y) >= lbl_80348F98 ||
        __fabs(frame->add_E8.z) >= lbl_80348F98) {
        frame->flags |= 0x40;
    }
    owner->sound_a_204 = ranges->sound_a_68;
    owner->sound_b_206 = ranges->sound_b_6C;
    if (frame->flags & 0x100) {
        frame->extra_10C = config->extra_2F0;
        frame->extra_10E = config->extra_2F4;
        frame->extra_110 = config->extra_2F8;
        frame->extra_112 = config->extra_2FC;
        frame->extra_116 = config->extra_300;
        frame->extra_114 = 0;
        frame->scale_120 = lbl_80348FB8 * config->extra_304;
        frame->extra_11C = config->extra_308;
        frame->alpha_118 = 0xFF;
        frame->red_119 = config->color_30C;
        frame->green_11A = config->color_310;
        frame->blue_11B = config->color_314;
        if (frame->extra_110 == 0) {
            frame->extra_110 = 1;
        }
        if (frame->scale_120 == lbl_80348F80) {
            frame->scale_120 = lbl_80348FBC;
        }
        if (frame->extra_10C + frame->extra_10E == 0) {
            frame->flags |= 0x1000;
        }
    }
}
