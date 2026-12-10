typedef int s32;

typedef struct LookupRecord {
    char pad_00[0x04];
    s32 key_04;
} LookupRecord;

extern LookupRecord **field_record_index;

/* Store a record in the lookup index at its key (0 <= key < 0x10000). */
void field_index_store(LookupRecord *record) {
    LookupRecord **table;
    s32 key;

    table = field_record_index;
    if (table == 0) {
        return;
    }

    key = record->key_04;
    if (key < 0) {
        return;
    }
    if (key >= 0x10000) {
        return;
    }

    table[key] = record;
}
