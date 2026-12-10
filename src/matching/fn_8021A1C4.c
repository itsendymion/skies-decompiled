typedef signed char s8;
typedef signed int s32;

extern s32 flag_425_test(s8 selector);

s32 ship_stats_active_selectors(s8 *output, void *context) {
    s32 result = 0;

    if (output != 0) {
        s8 *cursor = output;
        s32 selector = 0;
        s32 count = 0;

        while ((selector < 0x16) && (count < 0x16)) {
            if (flag_425_test((s8)selector) != 0) {
                *cursor = (s8)selector;
                count += 1;
                cursor += 1;
            }
            selector += 1;
        }

        result = count;
        {
            s32 index = count;

            while (index < 0x16) {
                output[index] = -1;
                index += 1;
            }
        }
    }

    return result;
}
