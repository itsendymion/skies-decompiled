typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct {
    s32 enabled_00;
    f32 velocity_04;
    f32 speed_08;
    f32 limit_0C;
} EffectSpringsStepSpring;

typedef struct {
    s16 active_00;
    s16 delay_02;
    u8 pad_04[0x08];
    EffectSpringsStepSpring springs_0C[8];
    f32 positions_8C[8];
    u8 pad_AC[0x08];
} EffectSpringsStepRecord;

extern const f32 lbl_80348BF0;
extern const f64 lbl_80348C10;

extern f64 __fabs(f64 value);

inline f64 fabs(f64 value)
{
    return __fabs(value);
}

void effect_springs_step(EffectSpringsStepRecord *record, s32 count)
{
    s32 i;
    s32 j;
    EffectSpringsStepSpring *spring;
    f32 *position;

    for (i = 0; i < count; i++, record++) {
        if (record->delay_02 > 0) {
            record->delay_02--;
        } else if (record->active_00 != 0) {
            position = record->positions_8C;
            spring = record->springs_0C;
            for (j = 0; j < 8; j++, spring++, position++) {
                if (spring->enabled_00 != 0) {
                    spring->speed_08 += spring->velocity_04;
                    *position += spring->speed_08;
                    if (spring->limit_0C != lbl_80348BF0 && (f32)fabs(spring->speed_08) >= spring->limit_0C) {
                        spring->velocity_04 = spring->velocity_04 * lbl_80348C10;
                    }
                }
            }
        }
    }
}
