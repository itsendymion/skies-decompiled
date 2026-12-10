typedef signed int s32;
typedef unsigned short u16;

extern float math_round_away_from_zero(float value);

s32 angle_ease_toward(s32 target, s32 current, float step) {
    s32 difference;

    difference =
        (u16)(target + (0x8000 - (u16)current)) - 0x8000;
    if (difference == 0) {
        return target;
    }
    return current +
           (s32)math_round_away_from_zero((float)difference / step);
}
