typedef unsigned int u32;
typedef unsigned short u16;
typedef struct LookupBlock LookupBlock;
typedef struct LookupResult {
    void *block_00;
    void *record_04;
    void *value_08;
} LookupResult;
typedef struct LookupNode {
    char pad_00[4];
    LookupBlock *block_04;
    char pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;
extern LookupNode *field_data_registry;
extern int field_data_find_record(u32 key, LookupBlock *block, LookupResult *result);

typedef struct LookupCursor {
    u32 key;
    LookupNode *node;
} LookupCursor;

void *field_record_find_from_file_twin(u32 key, u32 *value)
{
    LookupResult lookup;
    LookupCursor cursor;
    int found;
    if (value != 0 && *value != 0 && field_data_find_record((u16)key, (LookupBlock *)*value, &lookup) == 1)
        return lookup.record_04;
    cursor.node = field_data_registry;
    cursor.key = (u16)key;
    while (cursor.node != 0) {
        if (field_data_find_record(cursor.key, cursor.node->block_04, &lookup) == 1) {
            found = 1;
            goto lookup_done;
        }
        cursor.node = cursor.node->next_30;
    }
    found = 0;
lookup_done:
    if (found == 1) {
        if (value != 0) *value = (u32)lookup.block_00;
        return lookup.record_04;
    }
    return 0;
}
