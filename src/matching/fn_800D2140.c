typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct FadeLayerApplyFogColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} FadeLayerApplyFogColor;

typedef struct FadeLayerApplyFogLayer {
    u8 pad_00[0x10];
    u32 color_10;
    u8 pad_14[4];
    f32 height_18;
    f32 start_1C;
    f32 width_20;
    f32 end_24;
} FadeLayerApplyFogLayer;

extern FadeLayerApplyFogLayer fade_layer_current;
extern const f32 lbl_803493C8;
extern const f32 lbl_803493D0;
extern const f32 lbl_803493D4;
extern const f32 lbl_803493D8;
extern const f64 lbl_803493F8;
extern const f32 lbl_80349400;
extern const f32 lbl_80349404;
extern const f32 lbl_80349408;
extern f32 fog_near;
extern f32 fog_far;
extern int float_nan[];
extern int fdlibm_huge_value[];

#define NAN_VALUE (*(float *)float_nan)
#define HUGE_VALUE (*(float *)fdlibm_huge_value)

extern double __frsqrte(double value);
extern s32 stage_is_open_sky(void);
extern void fn_802517A8(s32 mode, FadeLayerApplyFogColor color, f32 first, f32 second, f32 third, f32 fourth);
extern void render_forget_loaded_state(void);

static inline double fn_800D2140_sqrt(double value)
{
    if (value > 0.0) {
        double estimate = __frsqrte(value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        return value * estimate;
    } else if (value == 0) {
        return 0;
    } else if (value) {
        return NAN_VALUE;
    }

    return HUGE_VALUE;
}

void fade_layer_apply_fog(void)
{
    FadeLayerApplyFogColor color;
    f32 start;
    f32 end;
    f32 span;
    f32 height;
    f32 width;
    f32 limit;
    f32 depth;
    f32 offset;
    f32 negative_height;
    f32 steps;
    f32 scaled;
    f32 remaining;
    f32 first;
    s32 count;
    u32 packed;

    width = fade_layer_current.width_20;
    height = fade_layer_current.height_18;
    if (width > lbl_803493D4) {
        width = lbl_803493D0;
    }
    limit = width * lbl_803493D8;
    if (height > limit) {
        height = limit;
    }
    start = fade_layer_current.start_1C;
    end = fade_layer_current.end_24;
    packed = fade_layer_current.color_10;
    span = end - start;
    color.alpha = 0xFF;
    color.red = packed >> 16;
    color.green = packed >> 8;
    color.blue = packed;
    if (span > lbl_803493C8) {
        if (stage_is_open_sky() == 0) {
            negative_height = -height;
            depth = (f32)(lbl_803493F8 * fn_800D2140_sqrt(-width) / (end * end + lbl_80349400));
            offset = depth - negative_height;
            scaled = start * offset;
            remaining = lbl_80349408 - end;
            fn_802517A8(4, color, negative_height - scaled * lbl_80349404,
                         remaining * offset + depth, -fog_near, -fog_far);
        } else {
            count = (s32)((width - height) / span);
            if (count < 0) {
                count = -count;
            }
            steps = (f32)count;
            first = -(steps * start + height);
            fn_802517A8(5, color, first, steps * end + first,
                         -fog_near, -fog_far);
        }
    } else {
        fn_802517A8(0, color, lbl_803493C8, lbl_803493C8, lbl_803493C8, lbl_803493C8);
    }
    render_forget_loaded_state();
}
