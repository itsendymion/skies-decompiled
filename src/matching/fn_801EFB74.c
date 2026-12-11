typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s16 key;
    s8 value;
    u8 pad3;
} InventoryTakeFromListEntry;

extern u8 game_progress[];

void inventory_take_from_list(s16 arg0, s32 arg1) {
    InventoryTakeFromListEntry *entries;
    InventoryTakeFromListEntry *cursor;
    s32 count;
    s32 i;

    switch (arg1) {
    case 0:
        count = 0x50;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x354);
        break;
    case 1:
        count = 0x50;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x494);
        break;
    case 2:
        count = 0x50;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x5D4);
        break;
    case 3:
        count = 0x50;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x714);
        break;
    case 4:
        count = 0x50;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x854);
        break;
    case 5:
        count = 0x28;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0xA0C);
        break;
    case 6:
        count = 0x28;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0xAAC);
        break;
    case 7:
        count = 0x1E;
        entries = (InventoryTakeFromListEntry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if (arg0 == cursor->key) {
            entries[i].value--;
            if (entries[i].value > 0) {
                return;
            }
            entries[i].key = -1;
            return;
        }
        i++;
        cursor++;
    } while (i < count);
}
