typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct CollisionReferenceResolveCollisionResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} CollisionReferenceResolveCollisionResource;

typedef struct CollisionReferenceResolveCollisionPoolEntry {
    CollisionReferenceResolveCollisionResource *resources_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 count_0A;
    u8 pad_0C[4];
} CollisionReferenceResolveCollisionPoolEntry;

typedef struct CollisionReferenceResolveCollisionRef {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 slot_2E;
} CollisionReferenceResolveCollisionRef;

extern s16 collision_pool_count;
extern CollisionReferenceResolveCollisionPoolEntry *collision_pool_table;

extern s16 collision_pool_find(CollisionReferenceResolveCollisionPoolEntry *entries, s32 count, u32 selector);

static inline s16 fn_80225958_find(CollisionReferenceResolveCollisionPoolEntry *entry, u16 selector)
{
    CollisionReferenceResolveCollisionResource *resource;
    s32 slot;

    resource = entry->resources_00;
    for (slot = 0; slot < entry->count_0A; resource++, slot++) {
        if (resource->selector_8E == selector) {
            return slot;
        }
    }
    return -1;
}

CollisionReferenceResolveCollisionResource *collision_reference_resolve(CollisionReferenceResolveCollisionRef *ref)
{
    CollisionReferenceResolveCollisionPoolEntry *table = collision_pool_table;
    CollisionReferenceResolveCollisionPoolEntry *entry = table;
    CollisionReferenceResolveCollisionResource *resource = 0;
    u16 selector;
    s16 index;
    s32 pool;
    s32 slot;
    s32 i;

    index = ref->pool_index_2C;
    if (index >= 0) {
        entry += index;
        if (entry->resources_00 != 0 && entry->selector_08 == ref->pool_selector_28) {
            if (ref->slot_2E >= 0) {
                resource = &entry->resources_00[ref->slot_2E];
                if (resource->selector_8E != ref->resource_selector_2A) {
                    resource = 0;
                }
            } else {
                slot = fn_80225958_find(entry, ref->resource_selector_2A);
                if (slot >= 0) {
                    resource = &entry->resources_00[slot];
                    ref->slot_2E = slot;
                }
            }
        } else {
            ref->pool_index_2C = -1;
        }
    } else {
        selector = ref->resource_selector_2A;
        if (ref->pool_selector_28 != 0xFFFF) {
            pool = collision_pool_find(table, collision_pool_count, ref->pool_selector_28);
            if (pool >= 0) {
                entry += pool;
                slot = fn_80225958_find(entry, selector);
                if (slot >= 0) {
                    resource = &entry->resources_00[slot];
                    ref->pool_index_2C = pool;
                    ref->slot_2E = slot;
                }
            }
        } else {
            for (i = 0; i < collision_pool_count; i++) {
                if (entry->resources_00 != 0) {
                    slot = fn_80225958_find(entry, selector);
                    if (slot >= 0) {
                        resource = &entry->resources_00[slot];
                        ref->pool_selector_28 = entry->selector_08;
                        ref->pool_index_2C = i;
                        ref->slot_2E = slot;
                        break;
                    }
                }
                entry++;
            }
        }
    }
    return resource;
}
