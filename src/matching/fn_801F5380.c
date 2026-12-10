#include "battle/boot/entry_init.h"

/* Returns the owned count of item 0x102 (used by the Moonberry screens). */
s32 moonberry_owned_count(void) {
    return inventory_owned_count(0x102);
}
