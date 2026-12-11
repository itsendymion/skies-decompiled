typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s8 key;
    char pad_01;
    s16 value;
} InventoryEquipmentValueByKeyEntry;

typedef struct {
    char pad_00[0x18];
    InventoryEquipmentValueByKeyEntry entries[4];
} InventoryEquipmentValueByKeyRow;

extern InventoryEquipmentValueByKeyRow accessory_records[];

s8 inventory_equipment_value_by_key(s16 arg0, s32 arg1) {
    s8 result = -1;
    InventoryEquipmentValueByKeyEntry *entry = accessory_records[arg0 - 0xA0].entries;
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
