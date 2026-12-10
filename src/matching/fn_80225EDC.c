typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RecordPoolEntry {
    void* allocation_00;
    void* resource_04;
    u16 selector_08;
    u16 field_0A;
    u32 field_0C;
} RecordPoolEntry;

extern s16 collision_pools_registered;
extern s16 collision_pool_count;
extern RecordPoolEntry* collision_pool_table;

extern void arena_free_list0_clone(void* resource);
extern s16 collision_pool_find(RecordPoolEntry* records, s16 count, u16 selector);

void collision_pools_release(void)
{
    RecordPoolEntry* entry;
    int index;

    for (index = 0; index < collision_pool_count; index++) {
        entry = &collision_pool_table[index];

        if (entry->allocation_00 != 0) {
            arena_free_list0_clone(entry->resource_04);
            entry->allocation_00 = 0;
            entry->selector_08 = 0xFFFF;
        }
    }

    collision_pools_registered = 0;
}
