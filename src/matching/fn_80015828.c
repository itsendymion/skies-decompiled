typedef signed char s8;
typedef signed int s32;

s32 name_is_ma1_or_ma2(const s8 *data)
{
    if ((data[0] == 'M' || data[0] == 'm') &&
        (data[1] == 'A' || data[1] == 'a') &&
        (data[3] == '1' || data[3] == '2')) {
        return 1;
    }
    return 0;
}
