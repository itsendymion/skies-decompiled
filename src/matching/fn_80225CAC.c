typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct CollisionResourceSelectEntryCollisionResource {
    s32 base_00;
    s16 index_04;
    u8 pad_06[2];
    void *cursor_08;
    u8 pad_0C[0x82];
    u16 selector_8E;
} CollisionResourceSelectEntryCollisionResource;

typedef struct CollisionResourceSelectEntryCollisionPoolEntry {
    CollisionResourceSelectEntryCollisionResource *resources_00;
    u8 *data_04;
    u16 selector_08;
    s16 count_0A;
    s16 limit_0C;
    u8 pad_0E[2];
} CollisionResourceSelectEntryCollisionPoolEntry;

extern s16 collision_pool_count;
extern CollisionResourceSelectEntryCollisionPoolEntry *collision_pool_table;

extern s16 collision_pool_find(CollisionResourceSelectEntryCollisionPoolEntry *entries, s32 count, u32 selector);

static inline s16 fn_80225CAC_find(CollisionResourceSelectEntryCollisionPoolEntry *entry, u16 selector)
{
    CollisionResourceSelectEntryCollisionResource *resource;
    s32 slot;

    resource = entry->resources_00;
    for (slot = 0; slot < entry->count_0A; resource++, slot++) {
        if (resource->selector_8E == selector) {
            return slot;
        }
    }
    return -1;
}

CollisionResourceSelectEntryCollisionResource *collision_resource_select_entry(u32 pool_selector, u16 resource_selector, s16 offset)
{
    CollisionResourceSelectEntryCollisionPoolEntry *entry = collision_pool_table;
    CollisionResourceSelectEntryCollisionResource *resource = 0;
    s32 slot;
    s32 i;
    s32 index;

    if ((u16)pool_selector != 0xFFFF) {
        slot = collision_pool_find(entry, collision_pool_count, pool_selector);
        if (slot >= 0) {
            entry += slot;
            slot = fn_80225CAC_find(entry, resource_selector);
            if (slot >= 0) {
                resource = &entry->resources_00[slot];
            }
        }
    } else {
        for (i = 0; i < collision_pool_count; i++) {
            if (entry->resources_00 != 0) {
                slot = fn_80225CAC_find(entry, resource_selector);
                if (slot >= 0) {
                    resource = &entry->resources_00[slot];
                    break;
                }
            }
            entry++;
        }
    }
    if (resource != 0) {
        if (offset >= 0) {
            index = resource->base_00 + offset;
            if (index < entry->limit_0C) {
                resource->index_04 = index;
                resource->cursor_08 = entry->data_04 + index * 8;
            } else {
                resource = 0;
            }
        } else {
            resource->index_04 = -1;
            resource->cursor_08 = 0;
        }
    }
    return resource;
}
