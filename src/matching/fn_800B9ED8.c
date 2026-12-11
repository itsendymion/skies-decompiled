typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct PutmodelExParamsFromSettingsSettings PutmodelExParamsFromSettingsSettings;
typedef struct PutmodelExParamsFromSettingsManager PutmodelExParamsFromSettingsManager;
typedef struct PutmodelExParamsFromSettingsOwner PutmodelExParamsFromSettingsOwner;
typedef struct PutmodelExParamsFromSettingsParams PutmodelExParamsFromSettingsParams;
typedef struct PutmodelExParamsFromSettingsInput PutmodelExParamsFromSettingsInput;

struct PutmodelExParamsFromSettingsSettings {
    u8 pad_00[0x50];
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u8 pad_60[0x4];
    u32 field_64;
    u8 pad_68[0x38];
    u32 field_a0;
    u8 pad_a4[0x9c];
    u32 field_140;
};

struct PutmodelExParamsFromSettingsManager {
    u8 pad_00[0x10];
    PutmodelExParamsFromSettingsSettings *settings_10;
};

struct PutmodelExParamsFromSettingsOwner {
    u8 pad_000[0x20];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    u8 pad_2c[0xd4];
    u32 field_100;
    u8 pad_104[0x72];
    u16 field_176;
    u8 pad_178[0x50];
    PutmodelExParamsFromSettingsManager *manager_1c8;
};

struct PutmodelExParamsFromSettingsInput {
    u8 pad_00[0x1c];
    s32 field_1c;
    s32 field_20;
};

struct PutmodelExParamsFromSettingsParams {
    u32 flags_00;
    u8 pad_04[0x76];
    u16 field_7a;
    s32 field_7c;
    s32 field_80;
    u8 field_84;
    u8 field_85;
    u8 field_86;
    u8 field_87;
    u8 pad_88[0x4];
    u32 field_8c;
    u8 pad_90[0x69];
    u8 field_f9;
    u8 pad_fa[0x7c];
};

extern const f32 lbl_80348F7C;
extern const f32 lbl_80348F80;
extern f32 byte_offset_from_255_scaled(u8 value);
extern void effect_blend_mode_apply(PutmodelExParamsFromSettingsInput *input, s32 mode, u8 *value);

void putmodel_ex_params_from_settings(PutmodelExParamsFromSettingsOwner *owner, PutmodelExParamsFromSettingsParams *params) {
    PutmodelExParamsFromSettingsSettings *settings;

    settings = owner->manager_1c8->settings_10;
    if (params->flags_00 & 4) {
        params->field_f9 = 0;
        effect_blend_mode_apply((PutmodelExParamsFromSettingsInput *)&params->pad_90,
                    settings->field_50, &params->field_f9);
        if (settings->field_a0 == 3) {
            params->field_7c = 1;
        } else {
            params->field_7c = 0;
        }
        params->field_85 = settings->field_54;
        params->field_86 = settings->field_58;
        params->field_87 = settings->field_5c;
        if (params->field_85 != 0 || params->field_86 != 0 ||
            params->field_87 != 0) {
            params->field_80 = 1;
        } else {
            params->field_80 = 0;
        }
        params->field_8c = owner->field_100;
        params->field_7a = settings->field_140;
    } else {
        owner->field_20 = byte_offset_from_255_scaled(settings->field_54);
        owner->field_24 = byte_offset_from_255_scaled(settings->field_58);
        owner->field_28 = byte_offset_from_255_scaled(settings->field_5c);
        if (lbl_80348F7C == owner->field_20 &&
            lbl_80348F7C == owner->field_24 &&
            lbl_80348F7C == owner->field_28) {
            owner->field_28 = lbl_80348F80;
            owner->field_24 = lbl_80348F80;
            owner->field_20 = lbl_80348F80;
        }
        if (settings->field_64 != 0) {
            owner->field_176 = 0;
        } else {
            owner->field_176 = 3;
        }
    }
}
