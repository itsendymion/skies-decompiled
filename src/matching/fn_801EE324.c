typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s8 key_00;
    char pad_01;
    s16 value_02;
} InventoryRecordValueForKeyRecord;

/* Returns the record's s16 value when its signed byte key matches, else 0. */
s32 inventory_record_value_for_key(InventoryRecordValueForKeyRecord *record, s32 key) {
    s32 result = 0;

    if (record->key_00 == key) {
        result = record->value_02;
    }

    return result;
}
