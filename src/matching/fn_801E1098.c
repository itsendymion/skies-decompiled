typedef signed char s8;
typedef signed int s32;

s32 string_compare_no_case(s8 *left, s8 *right)
{
    s32 y;
    s32 x;
    s32 upper;
    s32 lowered;
    s8 ch;
    s8 difference;

    while (*left != 0 || *right != 0) {
        y = *right++;
        x = *left++;
        upper = 0;
        if (y >= 'A' && y <= 'Z') {
            upper = 1;
        }
        if (upper != 0) {
            y += 0x20;
        }
        upper = 0;
        ch = x;
        if (x >= 'A' && ch <= 'Z') {
            upper = 1;
        }
        lowered = x;
        if (upper != 0) {
            lowered = x + 0x20;
        }
        difference = lowered - y;
        if (difference != 0) {
            return difference;
        }
    }
    return 0;
}
