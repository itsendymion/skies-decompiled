typedef unsigned int u32;
typedef unsigned long size_t;

typedef struct LookupRecord {
    char pad_00[0x04];
    u32 key_04;
    char pad_08[0x60];
} LookupRecord;

typedef struct LookupBlock {
    u32 count_00;
    LookupRecord *records_04;
} LookupBlock;

typedef struct LookupNode {
    char pad_00[0x04];
    LookupBlock *block_04;
    char pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;

extern LookupRecord **field_record_index;
extern LookupNode *field_data_registry;

extern void *arena_allocate_counted_flagged_list0(int heap, u32 size);
extern void *memset(void *dest, int value, size_t count);
extern void ship_shared_table_release_finished(void);

/*
 * Allocate the 0x10000-entry lookup index (field_record_index) and fill it from every
 * lookup block's 0x68-byte records, then let ship_shared_table_release_finished drop stale entries.
 */
void field_index_allocate(void) {
    LookupRecord **table;
    LookupNode *node;
    LookupBlock *block;
    u32 count;
    LookupRecord *record;
    u32 key;

    table = arena_allocate_counted_flagged_list0(1, 0x40000);
    field_record_index = table;
    if (table != 0) {
        if (table != 0) {
            memset(table, 0, 0x40000);
        }

        node = field_data_registry;
        while (node != 0) {
            block = node->block_04;
            if (field_record_index != 0 && block != 0) {
                record = block->records_04;
                count = block->count_00;
                /* do-while: a block with count 0 would underflow. */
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
