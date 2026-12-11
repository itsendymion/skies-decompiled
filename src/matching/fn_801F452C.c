typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s16 key;
    u8 value;
    u8 pad3;
} InventoryOwnedCountEntry;

extern u8 game_progress[];
extern s8 item_category_list_length(s32 arg0);
extern u32 item_category(s32 arg0);

/*
 * Returns the owned count of `arg0`: scans the inventory list of its id
 * bucket (item_category) in game_progress for the key; 0 when absent.
 */
s32 inventory_owned_count(s32 arg0) {
    InventoryOwnedCountEntry *entries;
    InventoryOwnedCountEntry *cursor;
    s32 count;
    s32 i;

    count = item_category_list_length(arg0); /* list length of the bucket (80, 40 or 30) */
    switch (item_category(arg0)) {
    case 0:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x354);
        break;
    case 1:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x494);
        break;
    case 2:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x5D4);
        break;
    case 3:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x714);
        break;
    case 4:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x854);
        break;
    case 5:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0xA0C);
        break;
    case 6:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0xAAC);
        break;
    case 7:
        entries = (InventoryOwnedCountEntry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if ((s16)arg0 == cursor->key) {
            return entries[i].value;
        }
        i++;
        cursor++;
    } while (i < count);

    return 0;
}
