typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct LargeEntry {
    u8 pad_00[6];
    s16 value_06;
    s16 value_08;
    s16 value_0A;
    u8 pad_0C[0x18];
} LargeEntry;

typedef struct SmallEntry {
    s16 value;
    u8 pad_02[8];
} SmallEntry;

typedef struct Table {
    u8 pad_00[0x3C];
    LargeEntry large[1];
    u8 pad_60[0x78];
    SmallEntry small[1];
    u8 pad_E2[0x28];
    s16 tail[1];
} Table;

typedef struct Root {
    u8 pad_00[0x24];
    Table *entries;
} Root;

extern Root *shop_screen_task;

s32 shop_row_has_equipped(s32 id, u8 index)
{
    s32 value = (s16)id;
    Table *entries = shop_screen_task->entries;

    if (value == entries->large[index].value_06) {
        return 1;
    }
    if (value == entries->large[index].value_08) {
        return 1;
    }
    if (value == entries->large[index].value_0A) {
        return 1;
    }
    if (value == entries->small[index].value) {
        return 1;
    }
    return value == entries->tail[index];
}
