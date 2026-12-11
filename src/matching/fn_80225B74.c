typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct CollisionResourceFindCollisionResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} CollisionResourceFindCollisionResource;

typedef struct CollisionResourceFindCollisionPoolEntry {
    CollisionResourceFindCollisionResource *resources_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 count_0A;
    u8 pad_0C[4];
} CollisionResourceFindCollisionPoolEntry;

extern s16 collision_pool_count;
extern CollisionResourceFindCollisionPoolEntry *collision_pool_table;

extern s16 collision_pool_find(CollisionResourceFindCollisionPoolEntry *entries, s32 count, u32 selector);

static inline s16 fn_80225B74_find(CollisionResourceFindCollisionPoolEntry *entry, u16 selector)
{
    CollisionResourceFindCollisionResource *resource;
    s32 slot;

    resource = entry->resources_00;
    for (slot = 0; slot < entry->count_0A; resource++, slot++) {
        if (resource->selector_8E == selector) {
            return slot;
        }
    }
    return -1;
}

CollisionResourceFindCollisionResource *collision_resource_find(u32 pool_selector, u16 resource_selector)
{
    CollisionResourceFindCollisionPoolEntry *entry = collision_pool_table;
    s32 slot;
    s32 i;

    if ((u16)pool_selector != 0xFFFF) {
        slot = collision_pool_find(entry, collision_pool_count, pool_selector);
        if (slot >= 0) {
            entry += slot;
            slot = fn_80225B74_find(entry, resource_selector);
            if (slot >= 0) {
                return &entry->resources_00[slot];
            }
        }
    } else {
        for (i = 0; i < collision_pool_count; i++) {
            if (entry->resources_00 != 0) {
                slot = fn_80225B74_find(entry, resource_selector);
                if (slot >= 0) {
                    return &entry->resources_00[slot];
                }
            }
            entry++;
        }
    }
    return 0;
}
