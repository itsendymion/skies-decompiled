typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleRollScaledAmountData {
    unsigned char pad_00[0x1C];
    s32 flags_1C;
    unsigned char pad_20[8];
    s16 values_28[6];
} BattleRollScaledAmountData;

extern f32 lbl_80348188;
extern f32 lbl_8034819C;
extern f32 lbl_803481A0;
extern f32 lbl_803481A4;
extern f32 lbl_803481A8;
extern f32 lbl_803481AC;
extern s32 game_rand(void);

s16 battle_roll_scaled_amount(s32 angle, s32 mode, BattleRollScaledAmountData *unused,
                BattleRollScaledAmountData *target)
{
    f32 value;
    f32 variation;
    s32 result;

    value = (f32)angle;
    if (value < 0.0f) {
        value = 0.0f;
    }
    variation = value;
    value *= lbl_8034819C;
    variation *= lbl_803481A0;
    value = variation * ((f32)game_rand() * lbl_803481A4) + value;

    if ((game_rand() & 7) == 0) {
        value += lbl_803481A8;
    }

    if (mode <= 5) {
        value *= (f32)target->values_28[mode];
        value /= lbl_80348188;
    }

    result = (s16)value;
    if ((target->flags_1C & 1) != 0) {
        result = (s16)(value * lbl_803481AC);
    }
    if (result >= 10000) {
        result = 9999;
    }
    return (s16)result;
}
