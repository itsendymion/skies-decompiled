typedef signed int s32;

static inline s32 fn_80090378_body(s32 value, s32 digits)
{
    s32 i;
    s32 divisor;

    divisor = 1;
    i = 0;

    while (i < digits - 1) {
        divisor *= 10;
        i++;
    }
    value = value / divisor;
    value = value % 10;
    return value;
}

s32 decimal_digit_at(s32 value, s32 digits)
{
    return fn_80090378_body(value, digits);
}
