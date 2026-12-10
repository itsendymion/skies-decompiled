typedef unsigned int u32;

typedef struct LookupRecord {
    char pad_00[0x04];
    u32 key_04;
    char pad_08[0x30];
    void *value_38;
    char pad_3C[0x2C];
} LookupRecord;

typedef struct LookupBlock {
    u32 count_00;
    LookupRecord *records_04;
} LookupBlock;

typedef struct LookupResult {
    LookupBlock *block_00;
    LookupRecord *record_04;
    void *value_08;
} LookupResult;

int field_data_find_record(u32 key, LookupBlock *block, LookupResult *result) {
    LookupRecord *record;
    u32 count;

    if (block == 0) {
        return 0;
    }

    record = block->records_04;
    count = block->count_00;
    do {
        if (record->key_04 == key) {
            result->block_00 = block;
            result->record_04 = record;
            result->value_08 = record->value_38;
            return 1;
        }
        count--;
        record++;
    } while (count != 0);

    result->block_00 = 0;
    result->record_04 = 0;
    result->value_08 = 0;
    return 0;
}
