typedef signed int s32;
typedef unsigned int u32;

typedef struct ShopHasItemsRoot {
    char pad_0[0x30];
    s32 *values;
} ShopHasItemsRoot;

extern ShopHasItemsRoot *shop_screen_task;

/* Returns 1 when the sum of the five menu counters (first word of each
 * 0x144-byte record at root +0x30) is nonzero.
 */
s32 shop_has_items(void) {
    s32 *values = shop_screen_task->values;
    s32 sum = values[0xF3];

    sum += values[0x00];
    sum += values[0x51];
    sum += values[0xA2];
    sum += values[0x144];

    return (s32)(((u32)(-sum) | (u32)sum) >> 31);
}
