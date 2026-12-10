typedef signed int s32;

s32 decimal_digit_count(s32 value)
{
    s32 i;

    for (i = 1; i < 15; i++) {
        value /= 10;
        if (value == 0) {
            return i;
        }
    }

    return 0;
}
