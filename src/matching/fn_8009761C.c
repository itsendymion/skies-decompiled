typedef signed int s32;
typedef unsigned short u16;

s32 angle_difference_wrapped(s32 arg0, s32 arg1) {
    s32 value = 0x8000 - (u16)arg1;
    value = arg0 + value;
    value = (u16)value;
    return value - 0x8000;
}
