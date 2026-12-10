typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn801C0CA0Root {
    u8 pad_00[0x24];
    u8 *entries;
} Fn801C0CA0Root;

extern Fn801C0CA0Root *shop_screen_task;

extern s32 equipment_check_usable(s32 index, s16 id);

u8 shop_count_rows_able_to_equip(s16 id)
{
    u32 index;
    u32 matches;

    index = matches = 0;
    do {
        if (equipment_check_usable(
                *(s8 *)(shop_screen_task->entries + index * 0x24 + 0x3C),
                id) != 0) {
            matches++;
        }
        index++;
    } while (index < shop_screen_task->entries[0x35]);

    return matches;
}
