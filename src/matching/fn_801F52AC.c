#include "battle/boot/entry_init.h"

extern s8 flag_group_classes[];
extern s32 flag_425_test(s8 index);

/*
 * Counts the set flags among 22 selectors (flag_425_test: bit 0x425 + i of
 * event_flag_bits): +1 for class 0 and +0x100 for class 1 (flag_group_classes).
 */
s32 flags_count_set_of_22(void) {
    s8 i;
    s32 result = 0;

    for (i = 0; i < 0x16; i++) {
        if (flag_425_test(i) != 0) {
            if (flag_group_classes[i] == 0) {
                result += 1;
            } else {
                result += 0x100;
            }
        }
    }

    return result;
}
