typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s8 key;
    char pad_01;
    s16 value;
} Entry801EF000;

typedef struct {
    char pad_00[0x18];
    Entry801EF000 entries[4];
} Row801EF000;

extern Row801EF000 accessory_records[];

s8 inventory_equipment_value_by_key(s16 arg0, s32 arg1) {
    s8 result = -1;
    Entry801EF000 *entry = accessory_records[arg0 - 0xA0].entries;
    s32 i = 0;

    do {
        if (entry->key == arg1) {
            result = entry->value;
            break;
        }
        i++;
        entry++;
    } while (i < 4);

    return result;
}
