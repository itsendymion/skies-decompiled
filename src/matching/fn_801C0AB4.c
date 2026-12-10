typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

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
    EntryTable* entries;
} Root;

extern Root* shop_screen_task;
extern s32 item_category(s16 id);
extern void party_member_set_weapon(s32 entry_id, s16 id);
extern void party_member_set_armor(s32 entry_id, s16 id);
extern void party_member_set_accessory(s32 entry_id, s16 id);

void shop_row_equip_item(s32 id, u8 index)
{
    s16 object_id = id;
    s8 entry_id;

    switch (item_category(object_id)) {
    case 0:
        entry_id = shop_screen_task->entries->entries[index].id;
        party_member_set_weapon(entry_id, object_id);
        break;
    case 1:
        entry_id = shop_screen_task->entries->entries[index].id;
        party_member_set_armor(entry_id, object_id);
        break;
    case 2:
        entry_id = shop_screen_task->entries->entries[index].id;
        party_member_set_accessory(entry_id, object_id);
        break;
    }
}
