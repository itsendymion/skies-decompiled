typedef unsigned int u32;
typedef unsigned long size_t;

typedef struct LookupRecord {
    char pad_00[4];
    u32 key_04;
    char pad_08[0x60];
} LookupRecord;

typedef struct LookupBlock {
    u32 count_00;
    LookupRecord *records_04;
} LookupBlock;

typedef struct LookupNode {
    char pad_00[4];
    LookupBlock *block_04;
    char pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;

extern LookupRecord **field_record_index;
extern u32 field_data_registry_count;
extern LookupNode *field_data_registry;
extern void arena_free_list0_clone(void *ptr);
extern void *memset(void *dest, int value, size_t count);
extern void ship_shared_table_release_finished(void);

void field_data_drop_node(LookupBlock *target)
{
    LookupNode *node;
    LookupNode **link;
    LookupBlock *block;
    u32 count;
    LookupRecord *record;
    u32 key;

    link = &field_data_registry;
    node = field_data_registry;
    while (node != 0) {
        if (node->block_04 == target) {
            *link = node->next_30;
            arena_free_list0_clone(node);
            field_data_registry_count--;
            break;
        }
        link = &node->next_30;
        node = node->next_30;
    }

    if (field_record_index != 0) {
        if (field_record_index != 0) {
            memset(field_record_index, 0, 0x40000);
        }
        node = field_data_registry;
        while (node != 0) {
            block = node->block_04;
            if (field_record_index != 0 && block != 0) {
                record = block->records_04;
                count = block->count_00;
                do {
                    key = record->key_04;
                    if (key < 0x10000U) {
                        field_record_index[key] = record;
                    }
                    count--;
                    record++;
                } while (count != 0);
            }
            node = node->next_30;
        }
        ship_shared_table_release_finished();
    }
}
