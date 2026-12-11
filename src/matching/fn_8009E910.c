typedef signed int s32;
typedef unsigned char u8;

typedef struct EffectBlendModeApplyRecord {
    u8 pad_00[0x1C];
    s32 field_1C;
    s32 field_20;
} EffectBlendModeApplyRecord;

/* Sets the render-state record's +0x1C/+0x20 pair (draw_context_fill_defaults defaults
 * 8/6) for an effect blend mode and normalises the alpha byte. */
void effect_blend_mode_apply(EffectBlendModeApplyRecord *arg0, s32 arg1, u8 *arg2) {
    s32 first;
    u8 value;

    if (arg0 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }

    switch (arg1) {
    case 0:
    default:
        first = 8;
        arg1 = 6;
        arg0->field_1C = first;
        arg0->field_20 = arg1;
        *arg2 = 0xFF;
        return;
    case 1:
        arg1 = 8;
        first = 6;
        arg0->field_1C = arg1;
        arg0->field_20 = first;
        value = *arg2;
        if (value == 0) {
            *arg2 = 0x80;
        /* Never true for a u8 value; retail keeps the test. */
        } else if (value > 0xFF) {
            *arg2 = 0xFF;
        }
        return;
    case 2:
        first = 8;
        arg1 = 10;
        arg0->field_1C = first;
        arg0->field_20 = arg1;
        *arg2 = 0xFF;
        return;
    case 3:
        first = 11;
        arg1 = 7;
        arg0->field_1C = first;
        arg0->field_20 = arg1;
        *arg2 = 0xFF;
        return;
    }
}
