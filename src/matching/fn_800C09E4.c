typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectKeyframeTrackRestartSettings {
    u8 pad_00[0x2c];
    f32 value_2c;
    f32 value_30;
    f32 value_34;
    void *value_38;
    void *value_3c;
    void *value_40;
    u32 value_44;
    u8 pad_48[0x20];
    f32 value_68;
} EffectKeyframeTrackRestartSettings;

typedef struct EffectKeyframeTrackRestartContext {
    u8 pad_00[0x10];
    EffectKeyframeTrackRestartSettings *settings_10;
} EffectKeyframeTrackRestartContext;

typedef struct EffectKeyframeTrackRestartOwner {
    u8 pad_000[0xb4];
    f32 field_b4;
    f32 field_b8;
    f32 field_bc;
    void *field_c0;
    void *field_c4;
    void *field_c8;
    u8 pad_cc[0x16c - 0xcc];
    u16 field_16c;
    u8 pad_16e[0x1c8 - 0x16e];
    EffectKeyframeTrackRestartContext *context_1c8;
    u8 pad_1cc[0x1fa - 0x1cc];
    u8 field_1fa;
    u8 field_1fb;
    u16 field_1fc;
    u8 pad_1fe[0x25c - 0x1fe];
    void *resource_25c;
} EffectKeyframeTrackRestartOwner;

extern const f32 lbl_80348F80;
extern void arena_free_list0(void *resource);
extern void light_track_resource_build(EffectKeyframeTrackRestartOwner *owner);
extern void effect_motion_start(EffectKeyframeTrackRestartOwner *owner, int index, f32 value);

void effect_keyframe_track_restart(EffectKeyframeTrackRestartOwner *owner) {
    EffectKeyframeTrackRestartSettings *settings = owner->context_1c8->settings_10;

    owner->field_1fa = 0;
    owner->field_1fb = 0;
    owner->field_1fc = 0;

    if (owner->resource_25c != 0) {
        if (owner->resource_25c != 0) {
            arena_free_list0(owner->resource_25c);
        }
        owner->resource_25c = 0;
    }

    light_track_resource_build(owner);
    effect_motion_start(owner, 0, settings->value_68);

    if (settings->value_44 == 1) {
        owner->field_b4 = settings->value_2c;
        owner->field_b8 = settings->value_30;
        owner->field_bc = settings->value_34;
        owner->field_c0 = settings->value_38;
        owner->field_c4 = settings->value_3c;
        owner->field_c8 = settings->value_40;
        owner->field_16c = 1;
    } else {
        owner->field_bc = lbl_80348F80;
        owner->field_b8 = lbl_80348F80;
        owner->field_b4 = lbl_80348F80;
        owner->field_c8 = 0;
        owner->field_c4 = 0;
        owner->field_c0 = 0;
        owner->field_16c = 0;
    }
}
