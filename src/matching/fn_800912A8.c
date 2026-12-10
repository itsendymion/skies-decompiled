typedef signed int s32;
typedef unsigned short u16;

s32 angle_step_toward_scaled(s32 value, s32 current, s32 minimum, s32 maximum) {
    s32 difference;

    difference = (u16)(value + (0x8000 - (u16)current)) - 0x8000;
    if (difference == 0) {
        return value;
    }
    if (difference < 0) {
        difference = -difference;
        minimum = -minimum;
    }
    if (maximum <= difference) {
        return current + minimum;
    }
    difference = minimum * difference / maximum;
    if (difference != 0) {
        return current + difference;
    }
    return value;
}
