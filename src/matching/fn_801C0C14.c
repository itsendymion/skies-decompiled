typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShopFirstRowAbleToEquipRoot {
    u8 pad_00[0x24];
    u8 *entries;
} ShopFirstRowAbleToEquipRoot;

extern ShopFirstRowAbleToEquipRoot *shop_screen_task;

extern s32 equipment_check_usable(s32 index, s16 id);

u8 shop_first_row_able_to_equip(s16 id)
{
    s32 offset;
    u32 index;

    offset = 0;
    index = 0;
    do {
        if (equipment_check_usable(
                *(s8 *)(shop_screen_task->entries + offset + 0x3C), id) != 0) {
            return index;
        }
        index++;
        offset += 0x24;
    } while (index < shop_screen_task->entries[0x35]);

    return 0;
}
