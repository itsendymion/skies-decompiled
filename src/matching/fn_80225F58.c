typedef signed short s16;
typedef unsigned short u16;

typedef struct RecordPoolEntry {
    void* allocation_00;
    void* resource_04;
    u16 selector_08;
    u16 field_0A;
    unsigned int field_0C;
} RecordPoolEntry;

extern s16 collision_pools_registered;
extern s16 collision_pool_count;
extern RecordPoolEntry* collision_pool_table;

extern void arena_free_list0_clone(void* resource);
extern s16 collision_pool_find(RecordPoolEntry* records, s16 count, u16 selector);

s16 collision_pool_release(u16 selector)
{
    RecordPoolEntry* entry;
    s16 index;

    index = collision_pool_find(collision_pool_table, collision_pool_count, selector);

    if (index >= 0) {
        entry = &collision_pool_table[index];

        arena_free_list0_clone(entry->resource_04);
        entry->allocation_00 = 0;
        entry->selector_08 = 0xFFFF;
        collision_pools_registered--;
    }

    return index;
}
