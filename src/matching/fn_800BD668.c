typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SnapshotEffectStateFromSettingsSource SnapshotEffectStateFromSettingsSource;
typedef struct SnapshotEffectStateFromSettingsOwner SnapshotEffectStateFromSettingsOwner;
typedef struct SnapshotEffectStateFromSettingsSettings SnapshotEffectStateFromSettingsSettings;
typedef struct SnapshotEffectStateFromSettingsState SnapshotEffectStateFromSettingsState;

struct SnapshotEffectStateFromSettingsSource {
    u8 pad_000[0x1c8];
    SnapshotEffectStateFromSettingsOwner *owner_1c8;
};

struct SnapshotEffectStateFromSettingsOwner {
    u8 pad_000[0x10];
    SnapshotEffectStateFromSettingsSettings *settings_010;
};

struct SnapshotEffectStateFromSettingsSettings {
    u8 pad_000[0x78];
    u32 count_078;
    u32 count_07c;
    u32 count_080;
    u32 count_084;
    u8 pad_088[0x8c - 0x88];
    u32 field_08c;
    u32 field_090;
    u32 count_094;
    u32 count_098;
    u32 count_09c;
    u32 count_0a0;
    u32 field_0a4;
    u32 field_0a8;
    u8 pad_0ac[0xb0 - 0xac];
    f32 vector_0b0;
    f32 vector_0b4;
    f32 vector_0b8;
    s32 field_0bc;
    s32 field_0c0;
    s32 field_0c4;
    f32 vector_0c8;
    f32 vector_0cc;
    f32 vector_0d0;
    f32 vector_0d4;
    f32 vector_0d8;
    f32 vector_0dc;
};

struct SnapshotEffectStateFromSettingsState {
    u32 flags;
    u8 pad_004[0xb8 - 0x04];
    f32 vector_b8;
    f32 vector_bc;
    f32 vector_c0;
    s16 count_c4;
    s16 count_c6;
    s32 field_c8;
    s32 field_cc;
    s32 field_d0;
    s16 count_d4;
    s16 count_d6;
    f32 vector_d8;
    f32 vector_dc;
    f32 vector_e0;
    s16 count_e4;
    s16 count_e6;
    f32 vector_e8;
    f32 vector_ec;
    f32 vector_f0;
    s16 count_f4;
    s16 count_f6;
    u8 pad_f8[0xfa - 0xf8];
    s16 count_fa;
    s16 count_fc;
    s16 count_fe;
    s16 count_100;
    s16 count_102;
    f32 scale_104;
    f32 scale_108;
};

__declspec(section ".sdata2") extern const f32 lbl_80348F70;
__declspec(section ".sdata2") extern const f32 lbl_80348F7C;
__declspec(section ".sdata2") extern const double lbl_80348F98;
__declspec(section ".sdata2") extern const double lbl_80348FA0;

extern double __fabs(double value);

#pragma fp_contract on
void snapshot_effect_state_from_settings(SnapshotEffectStateFromSettingsSource *source, SnapshotEffectStateFromSettingsState *state) {
    SnapshotEffectStateFromSettingsSettings *settings = source->owner_1c8->settings_010;

    state->count_fe = settings->count_084 + 1;
    state->count_fa = settings->count_084 + settings->count_080;
    state->count_fc = settings->count_078;
    state->count_100 = settings->count_07c + 1;
    state->count_102 = settings->count_080 + 1;
    state->scale_104 = lbl_80348F70 / (f32)state->count_100;
    state->scale_108 = lbl_80348F7C / (f32)state->count_102;

    state->count_c4 = settings->field_08c;
    state->count_c6 = settings->field_090;
    state->vector_b8 = settings->vector_0b0;
    state->vector_bc = settings->vector_0b4;
    state->vector_c0 = settings->vector_0b8;

    if (__fabs(state->vector_b8) >= lbl_80348F98 ||
        __fabs(state->vector_bc) >= lbl_80348F98 ||
        __fabs(state->vector_c0) >= lbl_80348F98) {
        state->flags |= 8;
    } else {
        state->flags &= 0xfffffff7;
    }

    state->count_d4 = settings->field_0a4;
    state->count_d6 = settings->field_0a8;
    state->field_c8 = settings->field_0bc;
    state->field_cc = settings->field_0c0;
    state->field_d0 = settings->field_0c4;

    if (state->field_d0 != 0 || state->field_cc != 0 || state->field_c8 != 0) {
        state->flags |= 0x10;
    } else {
        state->flags &= 0xffffffef;
    }

    state->count_e4 = settings->count_094;
    state->count_e6 = settings->count_098 + 1;
    state->vector_d8 = settings->vector_0c8;
    state->vector_dc = settings->vector_0cc;
    state->vector_e0 = settings->vector_0d0;

    if (__fabs(state->vector_d8) >= lbl_80348F98 ||
        __fabs(state->vector_dc) >= lbl_80348F98 ||
        __fabs(state->vector_e0) >= lbl_80348F98) {
        state->flags |= 0x20;
    } else {
        state->flags &= 0xffffffdf;
    }

    state->count_f4 = settings->count_09c;
    state->count_f6 = settings->count_0a0 + 1;
    state->vector_e8 = settings->vector_0d4;
    state->vector_ec = settings->vector_0d8;
    state->vector_f0 = settings->vector_0dc;

    if (__fabs(state->vector_e8) >= lbl_80348F98 ||
        __fabs(state->vector_ec) >= lbl_80348F98 ||
        __fabs(state->vector_f0) >= lbl_80348F98) {
        state->flags |= 0x40;
    } else {
        state->flags &= 0xffffffbf;
    }
}
