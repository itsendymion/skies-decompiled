typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectIntensityStartGlobal {
    u8 pad_0000[0x828];
    s32 handle;
    s32 mode;
    f32 amount;
    s32 integer;
    u8 pad_0838[0x412];
    u8 mode_byte;
    u8 timer;
} EffectIntensityStartGlobal;

extern EffectIntensityStartGlobal field_script_state;
extern s32 active_pad_index;
extern s32 rumble_channel_available(s32 handle);
extern f32 lbl_8034C2F8;
extern f32 lbl_8034C300;
extern f32 lbl_8034C304;
extern f32 lbl_8034C308;
extern f32 lbl_8034C30C;
extern f32 lbl_8034C310;
extern f32 lbl_8034C314;
extern f32 lbl_8034C318;

/* Start or update the shared effect-intensity state in field_script_state (ticked by
 * field_script_runtime_tick): mode 1 quantises the amount to 1..7 (or keeps a sub-one amount
 * with a fixed magnitude byte), mode 2 stores the decay length. */
void effect_intensity_start(s16 mode, f32 amount)
{
    s32 handle;

    if (rumble_channel_available(active_pad_index) != 0) {
        handle = active_pad_index;
    } else {
        handle = -1;
    }
    field_script_state.handle = handle;

    /* Mode 3 (script_rumble_advance keyframe sequence) is not overridden by mode 1. */
    if (field_script_state.mode == 3 && mode == 1) {
        return;
    }

    field_script_state.mode = mode;
    if (mode == 1) {
        /* Byte +0xC4B; its consumer is not identified. */
        field_script_state.timer = 30;
        if (amount >= lbl_8034C300) {
            field_script_state.amount = lbl_8034C300;
        } else if (amount >= lbl_8034C304) {
            field_script_state.amount = lbl_8034C304;
        } else if (amount >= lbl_8034C308) {
            field_script_state.amount = lbl_8034C308;
        } else if (amount >= lbl_8034C30C) {
            field_script_state.amount = lbl_8034C30C;
        } else if (amount >= lbl_8034C310) {
            field_script_state.amount = lbl_8034C310;
        } else if (amount >= lbl_8034C314) {
            field_script_state.amount = lbl_8034C314;
        } else if (amount >= lbl_8034C2F8) {
            field_script_state.amount = lbl_8034C2F8;
        } else if (amount >= lbl_8034C318) {
            field_script_state.amount = amount;
            /* 0.5 <= amount < 1: raw amount, magnitude byte 7. */
            field_script_state.mode_byte = 7;
            field_script_state.timer = 59;
        } else {
            field_script_state.amount = amount;
            field_script_state.mode_byte = 1;
            field_script_state.timer = 59;
        }
    } else if (mode == 2) {
        /* Mode 2: number of ticks over which field_script_runtime_tick decays the amount. */
        field_script_state.integer = (s32)amount;
    }
}
