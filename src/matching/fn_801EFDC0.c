typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s16 key;
    s8 value;
    u8 pad3;
} InventoryAddToListEntry;

extern u8 game_progress[];

void inventory_add_to_list(s16 arg0, s32 arg1) {
    InventoryAddToListEntry *cursor;
    InventoryAddToListEntry *entries;
    s32 i;
    s32 count;

    switch (arg1) {
    case 0:
        count = 0x50;
        entries = (InventoryAddToListEntry *)(game_progress + 0x354);
        break;
    case 1:
        count = 0x50;
        entries = (InventoryAddToListEntry *)(game_progress + 0x494);
        break;
    case 2:
        count = 0x50;
        entries = (InventoryAddToListEntry *)(game_progress + 0x5D4);
        break;
    case 3:
        count = 0x50;
        entries = (InventoryAddToListEntry *)(game_progress + 0x714);
        break;
    case 4:
        count = 0x50;
        entries = (InventoryAddToListEntry *)(game_progress + 0x854);
        break;
    case 5:
        count = 0x28;
        entries = (InventoryAddToListEntry *)(game_progress + 0xA0C);
        break;
    case 6:
        count = 0x28;
        entries = (InventoryAddToListEntry *)(game_progress + 0xAAC);
        break;
    case 7:
        count = 0x1E;
        entries = (InventoryAddToListEntry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if (arg0 == cursor->key) {
            if (entries[i].value < 99) {
                entries[i].value++;
            }
            return;
        }
        i++;
        cursor++;
    } while (i < count);

    i = 0;
    cursor = entries;
    do {
        if (cursor->key == -1) {
            entries[i].key = arg0;
            entries[i].value = 1;
            return;
        }
        i++;
        cursor++;
    } while (i < count);
}
