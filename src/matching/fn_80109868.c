typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LookupEntry {
    u8 pad_00[0x04];
    u32 selector_04;
    u8 pad_08[0x30];
    void *resource_38;
    u8 pad_3c[0x2c];
} LookupEntry;

typedef struct LookupBlock {
    u32 count_00;
    LookupEntry *entries_04;
} LookupBlock;

typedef struct LookupNode {
    u8 pad_00[0x04];
    LookupBlock *block_04;
    void *pending_08;
    signed char key_0C[0x20];
    int mode_2C;
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern u32 field_data_registry_count;
extern void *field_record_index;

extern void *file_request_take_result(void *owner);
extern void file_request_cancel_owner(void *request);
extern void field_data_teardown(LookupBlock *block);
extern void arena_free_list0_clone(void *ptr);
extern void *memset(void *dest, int value, unsigned long size);
extern void ship_shared_table_release_finished(void);

static inline LookupNode *find_node(void *block)
{
    LookupNode *node;

    node = field_data_registry;
    while (node != 0) {
        if (node->block_04 == block) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

/*
 * Drain the lookup-node list field_data_registry at shutdown: release blocks and
 * pending loader requests, then clear the node count and the 0x10000-entry
 * index field_record_index.
 */
void field_data_registry_drain(void)
{
    LookupNode **link;
    LookupNode *cursor;
    u32 count;
    LookupEntry *entry;
    u32 selector;

    while (field_data_registry != 0) {
        LookupNode *node;

        node = field_data_registry;
        /* Unnamed or mode-1 head: unlink and free it, then rebuild the index. */
        if (node->key_0C[0] == 0 || node->mode_2C == 1) {
            LookupBlock *block;

            block = node->block_04;
            if (block != 0) {
                link = &field_data_registry;
                cursor = field_data_registry;
                while (cursor != 0) {
                    if (cursor->block_04 == block) {
                        *link = cursor->next_30;
                        arena_free_list0_clone(cursor);
                        field_data_registry_count--;
                        break;
                    }
                    link = &cursor->next_30;
                    cursor = cursor->next_30;
                }

                if (field_record_index != 0) {
                    /* 65536 record pointers; the doubled null test is retail-visible. */
                    if (field_record_index != 0) memset(field_record_index, 0, 0x40000);
                    cursor = field_data_registry;
                    while (cursor != 0) {
                        LookupBlock *block = cursor->block_04;
                        if (field_record_index != 0 && block != 0) {
                            entry = block->entries_04;
                            count = block->count_00;
                            do {
                                selector = entry->selector_04;
                                if (selector < 0x10000U) {
                                    ((void **)field_record_index)[selector] = entry;
                                }
                                count--;
                                entry++;
                            } while (count != 0);
                        }
                        cursor = cursor->next_30;
                    }
                    ship_shared_table_release_finished();
                }
            }
        }

        /* Retail reads the new head without a null check; it is null once the last node is gone. */
        if (((LookupNode *)field_data_registry)->key_0C[0] == 0 &&
            ((LookupNode *)field_data_registry)->mode_2C != 0) {
            continue;
        }

        if (((LookupNode *)field_data_registry)->block_04 != 0) {
            if (((LookupNode *)field_data_registry)->pending_08 != 0) {
                LookupNode *owner_node;
                void *owner;

                /* A finished loader returns its block; clear the pending link of that block's node. */
                owner = file_request_take_result(((LookupNode *)field_data_registry)->pending_08);
                if (owner != 0) {
                    owner_node = find_node(owner);
                    owner_node->pending_08 = 0;
                }
                ((LookupNode *)field_data_registry)->pending_08 = 0;
            }
            /* Tears down the block and unlinks its node. */
            field_data_teardown(((LookupNode *)field_data_registry)->block_04);
        } else {
            if (((LookupNode *)field_data_registry)->pending_08 != 0) {
                /* Block-less node: cancel its request, then pop and free it. */
                file_request_cancel_owner(((LookupNode *)field_data_registry)->pending_08);
                ((LookupNode *)field_data_registry)->pending_08 = 0;
            }
            cursor = field_data_registry;
            field_data_registry = cursor->next_30;
            arena_free_list0_clone(cursor);
        }
    }

    field_data_registry_count = 0;
    if (field_record_index != 0) {
        memset(field_record_index, 0, 0x40000);
    }
}
