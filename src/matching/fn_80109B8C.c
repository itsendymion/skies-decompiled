typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LookupEntry {
    u8 pad_00[0x04];
    u32 selector_04;
    u8 pad_08[0x30];
    void *resource_38;
    u8 pad_3C[0x2C];
} LookupEntry;

typedef struct LookupBlock {
    u32 count_00;
    LookupEntry *entries_04;
} LookupBlock;

typedef struct LookupNode {
    void *selector_00;
    LookupBlock *block_04;
    u8 pad_08[0x28];
    struct LookupNode *next_30;
} LookupNode;

typedef struct LookupResource {
    u8 pad_00[0x18];
    u8 active_18;
    u8 pad_19[0x0B];
    void *owner_24;
} LookupResource;

typedef struct LookupOwner {
    u8 pad_00[0x1BC];
    void *resource_1BC;
} LookupOwner;

extern LookupNode *field_data_registry;
extern u32 field_data_registry_count;
extern void *field_record_index;

extern int light_area_release_file(void *block);
extern int collision_pool_release(unsigned short selector);
extern void *task_is_linked(void *resource);
extern int task_release(void *resource);
extern void collision_list_unlink(void *resource);
extern void texture_cache_release_archive(void *block, int value);
extern void arena_free_list0(void *resource);
extern void arena_free_list0_clone(void *block);
extern void *memset(void *dest, int value, unsigned long size);
extern void ship_shared_table_release_finished(void);

static inline LookupNode *find_node(LookupBlock *block) {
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

static inline void release_entries(LookupBlock *block) {
    LookupOwner *owner;
    LookupEntry *entry;
    u32 count;

    count = block->count_00;
    entry = block->entries_04;
    while (count--) {
        if (entry->resource_38 != 0 && task_is_linked(entry->resource_38) != 0 &&
            (((LookupResource *)entry->resource_38)->active_18 & 1) != 0 &&
            task_release(entry->resource_38) == 0) {
            owner = (LookupOwner *)((LookupResource *)entry->resource_38)->owner_24;
            if (owner->resource_1BC != 0) {
                collision_list_unlink(owner->resource_1BC);
                arena_free_list0(owner->resource_1BC);
                owner->resource_1BC = 0;
            }
        }
        entry++;
    }
}

static inline void remove_node(LookupBlock *block) {
    LookupNode **link;
    LookupNode *node;

    link = &field_data_registry;
    node = field_data_registry;
    while (node != 0) {
        if (node->block_04 == block) {
            *link = node->next_30;
            arena_free_list0_clone(node);
            field_data_registry_count--;
            break;
        }
        link = &node->next_30;
        node = node->next_30;
    }
}

void field_data_teardown(LookupBlock *block) {
    LookupNode *node;
    LookupNode *cursor;
    LookupBlock *cursor_block;
    u32 count;
    LookupEntry *entry;
    int selector;

    if (block == 0) {
        return;
    }

    light_area_release_file(block);
    node = find_node(block);
    if (node != 0) {
        selector = (int)node->selector_00;
    } else {
        selector = -1;
    }
    if (selector != -1 && selector != 0x7FFF) {
        collision_pool_release((unsigned short)selector);
    }

    release_entries(block);
    texture_cache_release_archive(block, 0);
    arena_free_list0_clone(block);
    remove_node(block);

    if (field_record_index != 0) {
        if (field_record_index != 0) {
            memset(field_record_index, 0, 0x40000);
        }
        cursor = field_data_registry;
        while (cursor != 0) {
            cursor_block = cursor->block_04;
            if (field_record_index != 0 && cursor_block != 0) {
                entry = cursor_block->entries_04;
                count = cursor_block->count_00;
                do {
                    selector = entry->selector_04;
                    if (selector < 0x10000U) {
                        ((void **)field_record_index)[selector] = entry;
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            cursor = cursor->next_30;
        }
        ship_shared_table_release_finished();
    }
}
