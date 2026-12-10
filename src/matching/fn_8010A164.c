typedef unsigned int u32;

typedef struct LookupRecord {
    char pad_00[0x38];
    void *value_38;
} LookupRecord;

typedef struct LookupNode {
    char pad_00[0x04];
    void *block_04;
    char pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;

typedef struct LookupResult {
    char pad_00[0x08];
    void *value_08;
} LookupResult;

extern LookupRecord **field_record_index;
extern LookupNode *field_data_registry;

extern int field_data_find_record(u32 key, void *block, LookupResult *result);

/*
 * Return the value (+0x38) of the lookup record with this key: index fast path,
 * then a linear search of every lookup block via field_data_find_record.
 */
void *field_index_spawned_object(u32 key) {
    void *value;
    LookupRecord **table;
    LookupRecord *record;
    LookupNode *node;
    LookupResult result;

    value = 0;
    table = field_record_index;
    if (table != 0 && key < 0x10000U) {
        record = table[key];
        if (record != 0) {
            value = record->value_38;
        }
        if (value != 0) {
            return value;
        }
    }

    node = field_data_registry;
    value = 0;
    while (node != 0) {
        if (field_data_find_record(key, node->block_04, &result) == 1) {
            value = result.value_08;
            break;
        }
        node = node->next_30;
    }

    return value;
}
