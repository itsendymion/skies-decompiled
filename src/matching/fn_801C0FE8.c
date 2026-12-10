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
extern s32 item_category(s16 value);

void inventory_remove_count(s16 id, s32 mode)
{
    Entry *cursor;
    s32 i;
    Entry *entries;
    s32 count;

    switch (item_category(id)) {
    case 0:
        count = 0x50;
        entries = (Entry *)(game_progress + 0x354);
        break;
    case 1:
        count = 0x50;
        entries = (Entry *)(game_progress + 0x494);
        break;
    case 2:
        count = 0x50;
        entries = (Entry *)(game_progress + 0x5D4);
        break;
    case 3:
        count = 0x50;
        entries = (Entry *)(game_progress + 0x714);
        break;
    case 4:
        count = 0x50;
        entries = (Entry *)(game_progress + 0x854);
        break;
    case 5:
        count = 0x28;
        entries = (Entry *)(game_progress + 0xA0C);
        break;
    case 6:
        count = 0x28;
        entries = (Entry *)(game_progress + 0xAAC);
        break;
    case 7:
        count = 0x1E;
        entries = (Entry *)(game_progress + 0x994);
        break;
    }

    cursor = entries;
    i = 0;
    do {
        if (id == cursor->key) {
            entries[i].value -= mode;
            if ((s8)entries[i].value <= 0) {
                entries[i].key = -1;
                entries[i].value = 0;
            }
            return;
        }
        i++;
        cursor++;
    } while (i < count);
}
