typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopItemCountByCategoryRoot {
    char pad_0[0x30];
    u32 *values;
} ShopItemCountByCategoryRoot;

extern ShopItemCountByCategoryRoot *shop_screen_task;

/* Returns the low 16 bits of one of the five menu counters by selector
 * (0..4); other selectors give 0.
 */
u16 shop_item_count_by_category(u32 arg0) {
    switch ((u16)arg0) {
    case 0:
        return shop_screen_task->values[0xF3];
    case 1:
        return shop_screen_task->values[0];
    case 2:
        return shop_screen_task->values[0x51];
    case 3:
        return shop_screen_task->values[0xA2];
    case 4:
        return shop_screen_task->values[0x144];
    default:
        return 0;
    }
}
