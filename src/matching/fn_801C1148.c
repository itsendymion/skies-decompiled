typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct Entry {
    s16 key;
    u8 value;
    u8 pad_03;
} Entry;

extern u8 game_progress[];
extern s8 item_category_list_length(s16 value);
extern s32 item_category(s16 value);

void inventory_add_count(s16 id, s32 mode)
{
    Entry *cursor;
    s32 i;
    Entry *entries;
    s32 count;

    count = item_category_list_length(id);
    switch (item_category(id)) {
    case 0:
        entries = (Entry *)(game_progress + 0x354);
        break;
    case 1:
        entries = (Entry *)(game_progress + 0x494);
        break;
    case 2:
        entries = (Entry *)(game_progress + 0x5D4);
        break;
    case 3:
        entries = (Entry *)(game_progress + 0x714);
        break;
    case 4:
        entries = (Entry *)(game_progress + 0x854);
        break;
    case 5:
        entries = (Entry *)(game_progress + 0xA0C);
        break;
    case 6:
        entries = (Entry *)(game_progress + 0xAAC);
        break;
    case 7:
        entries = (Entry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if (id == cursor->key) {
            entries[i].value += mode;
            if ((s8)entries[i].value >= 99) {
                entries[i].value = 99;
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
            entries[i].key = id;
            entries[i].value = mode;
            return;
        }
        i++;
        cursor++;
    } while (i < count);
}
