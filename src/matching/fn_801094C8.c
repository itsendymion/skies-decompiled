typedef unsigned int u32;

typedef struct LookupResult {
    void *block_00;
    void *record_04;
    void *value_08;
} LookupResult;

typedef struct LookupNode {
    char pad_00[4];
    void *block_04;
    char pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern int field_data_find_record(u32 key, void *block, LookupResult *result);

void *field_record_spawned_object(u32 key)
{
    LookupNode *node;
    void *value;
    LookupResult result;

    value = 0;
    node = field_data_registry;
    while (node != 0) {
        if (field_data_find_record(key, node->block_04, &result) == 1) {
            value = result.value_08;
            break;
        }
        node = node->next_30;
    }
    return value;
}
