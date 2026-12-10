#include "battle/boot/entry_init.h"

/* Removes `count` copies of item 0x102 (Moonberry exchange, moonberry_screen_input). */
void moonberry_remove(s8 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        inventory_take_item(0x102);
    }
}
