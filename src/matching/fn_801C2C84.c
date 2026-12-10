typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Entry {
    s8 id;
    u8 pad_01[0x23];
} Entry;

typedef struct EntryTable {
    u8 pad_00[0x3C];
    Entry entries[1];
} EntryTable;

typedef struct Root {
    u8 pad_00[0x24];
    EntryTable *entries;
} Root;

typedef struct Record {
    u8 pad_00[0x0F];
    u8 value_0F;
    u8 pad_10[0x4C];
} Record;

extern Root *shop_screen_task;
extern Record game_progress[];

u8 shop_row_weapon_element(u8 index) {
    Record *record = (Record *)((u8 *)game_progress +
        ((u16)shop_screen_task->entries->entries[index].id * 0x5C));
    return record->value_0F;
}
