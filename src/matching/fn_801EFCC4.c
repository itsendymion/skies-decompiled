typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s16 key;
    u8 value;
    u8 pad3;
} InventoryCountInListEntry;

extern u8 game_progress[];

/*
 * Returns the quantity of item id in the category's inventory list in
 * game_progress, or 0 when absent.
 */
u8 inventory_count_in_list(s16 arg0, u32 arg1) {
    InventoryCountInListEntry *entries;
    InventoryCountInListEntry *cursor;
    s32 count;
    s32 i;

    switch (arg1) {
    case 0:
        count = 0x50;
        entries = (InventoryCountInListEntry *)(game_progress + 0x354);
        break;
    case 1:
        count = 0x50;
        entries = (InventoryCountInListEntry *)(game_progress + 0x494);
        break;
    case 2:
        count = 0x50;
        entries = (InventoryCountInListEntry *)(game_progress + 0x5D4);
        break;
    case 3:
        count = 0x50;
        entries = (InventoryCountInListEntry *)(game_progress + 0x714);
        break;
    case 4:
        count = 0x50;
        entries = (InventoryCountInListEntry *)(game_progress + 0x854);
        break;
    case 5:
        count = 0x28;
        entries = (InventoryCountInListEntry *)(game_progress + 0xA0C);
        break;
    case 6:
        count = 0x28;
        entries = (InventoryCountInListEntry *)(game_progress + 0xAAC);
        break;
    /* Category 7 lies between categories 4 and 5 in memory. */
    case 7:
        count = 0x1E;
        entries = (InventoryCountInListEntry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if (arg0 == cursor->key) {
            return entries[i].value;
        }
        i++;
        cursor++;
    } while (i < count);

    return 0;
}
