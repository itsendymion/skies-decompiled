typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct FadeLayerResetChannel {
    f32 value_00;
    f32 target_04;
    f32 factor_08;
    s32 angle_0C;
    s32 step_10;
    s32 count_14;
} FadeLayerResetChannel;

typedef struct FadeLayerResetFade {
    s16 state_00[2];
    FadeLayerResetChannel channels_04[2];
} FadeLayerResetFade;

typedef struct FadeLayerResetPair {
    u32 word_00;
    u32 word_04;
} FadeLayerResetPair;

typedef struct FadeLayerResetLayer {
    s8 flag_00;
    s8 mode_01;
    s8 enabled_02;
    s8 kind_03;
    s16 level_04;
    s16 ready_06;
    FadeLayerResetPair pair_08;
    u32 word_10;
    u8 pad_14[4];
    f32 float_18;
    f32 float_1C;
    f32 float_20;
    f32 float_24;
    u16 target_28;
    u16 field_2A;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    s32 count_3C;
} FadeLayerResetLayer;

typedef struct FadeLayerResetBlock {
    u8 pad_00[0x24];
    s32 steps_24;
    u8 pad_28[0x20];
    s32 steps_48;
} FadeLayerResetBlock;

typedef struct FadeLayerResetOutput {
    f32 value_00;
    s32 angle_04;
} FadeLayerResetOutput;

typedef struct FadeLayerResetOutputs {
    u8 pad_00[0x3C];
    FadeLayerResetOutput outputs_3C[2];
} FadeLayerResetOutputs;

/* The fade module's private state, held together in one section base by
 * retail (translation-unit-local objects). */
static FadeLayerResetFade fade_waves;
static FadeLayerResetBlock fade_layer_tweens;
static FadeLayerResetLayer fade_layer_request;
static FadeLayerResetLayer fade_layer_current;

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_800D3464_state(u32 which)
{
    if (which == 0) {
        return &fade_waves;
    }
    if (which == 1) {
        return &fade_layer_tweens;
    }
    if (which == 2) {
        return &fade_layer_request;
    }
    return &fade_layer_current;
}

extern FadeLayerResetOutputs live_camera;

void fade_layer_reset(void)
{
    fade_layer_tweens.steps_24 = 0;
    fade_layer_tweens.steps_48 = 0;
    fade_layer_current.flag_00 = 0;
    fade_layer_current.kind_03 = 0;
    fade_layer_current.enabled_02 = 0;
    fade_layer_current.ready_06 = 1;
    fade_layer_request.flag_00 = 0;
    fade_layer_request.level_04 = 0;
    fade_layer_request.kind_03 = 0;
    fade_layer_current.level_04 = 0;
    fade_layer_current.pair_08.word_04 = 0xFF000000;
    fade_layer_current.pair_08.word_00 = 0xFF000000;
    fade_layer_request.pair_08.word_04 = 0xFF000000;
    fade_layer_request.pair_08.word_00 = 0xFF000000;
    fade_layer_current.mode_01 = 0;
    fade_layer_request.mode_01 = 0;
    fade_layer_current.word_10 = 0xFFFF0000;
    fade_layer_request.word_10 = 0xFF000000;
    fade_layer_current.float_18 = -1.0f;
    fade_layer_request.float_18 = -1.0f;
    fade_layer_current.float_1C = 0.0f;
    fade_layer_request.float_1C = 0.0f;
    fade_layer_current.float_24 = 1.0f;
    fade_layer_request.float_24 = 1.0f;
    fade_layer_current.float_20 = -65536.0f;
    fade_layer_request.float_20 = -65536.0f;
    fade_layer_current.target_28 = 0xFFFF;
    fade_layer_request.target_28 = 0xFFFF;
    fade_layer_current.field_2A = 0xFFFF;
    fade_layer_request.field_2A = 0xFFFF;
    fade_layer_current.field_30 = 0;
    fade_layer_current.field_2C = 0;
    fade_layer_request.field_30 = 0;
    fade_layer_current.field_38 = 0;
    fade_layer_current.field_34 = 0;
    fade_layer_request.field_38 = 0;
    fade_layer_current.count_3C = -1;
    fade_waves.state_00[1] = 0;
    fade_waves.state_00[0] = 0;
    fade_waves.channels_04[1].target_04 = 0.0f;
    fade_waves.channels_04[1].value_00 = 0.0f;
    fade_waves.channels_04[0].target_04 = 0.0f;
    fade_waves.channels_04[0].value_00 = 0.0f;
    fade_waves.channels_04[1].step_10 = 0;
    fade_waves.channels_04[1].angle_0C = 0;
    fade_waves.channels_04[0].step_10 = 0;
    fade_waves.channels_04[0].angle_0C = 0;
    fade_waves.channels_04[1].count_14 = 0;
    fade_waves.channels_04[0].count_14 = 0;
    live_camera.outputs_3C[1].value_00 = 0.0f;
    live_camera.outputs_3C[0].value_00 = 0.0f;
    fade_layer_request.flag_00 = 1;
    fade_layer_request.level_04 = 1;
}
