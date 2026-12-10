typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;

typedef struct Row {
    s8 id_00;
    u8 pad_01[0x23];
} Row;

typedef struct EntryTable {
    u8 pad_00[0x3C];
    Row rows[1];
} EntryTable;

typedef struct Root {
    u8 pad_00[0x24];
    EntryTable *entries_24;
} Root;

extern Root *shop_screen_task;
extern u8 game_progress[];

void shop_row_set_weapon_element(u8 index, u8 value) {
    u16 row = shop_screen_task->entries_24->rows[index].id_00;
    *(u8 *)(game_progress + row * 0x5C + 0x0F) = value;
}
