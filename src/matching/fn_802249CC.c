typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundProbeLinkedVec3f {
    f32 x, y, z;
} GroundProbeLinkedVec3f;

typedef struct GroundProbeLinkedVec3Pair {
    GroundProbeLinkedVec3f first;
    GroundProbeLinkedVec3f second;
} GroundProbeLinkedVec3Pair;

typedef struct GroundProbeLinkedCollisionState {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} GroundProbeLinkedCollisionState;

typedef struct GroundProbeLinkedCollisionResource {
    u8 pad_00[0x6C];
    s16 links_6C[0x10];
    s16 link_count_8C;
    u16 selector_8E;
} GroundProbeLinkedCollisionResource;

typedef struct GroundProbeLinkedCollisionPoolEntry {
    GroundProbeLinkedCollisionResource *resources_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 count_0A;
    u8 pad_0C[4];
} GroundProbeLinkedCollisionPoolEntry;

extern s16 collision_pools_registered;
extern GroundProbeLinkedCollisionPoolEntry *collision_pool_table;
extern s32 ground_probe_node_tree(void *, GroundProbeLinkedCollisionState *, GroundProbeLinkedVec3f *,
                       GroundProbeLinkedCollisionResource *);

static inline s16 fn_802249CC_find(GroundProbeLinkedCollisionPoolEntry *entry, u16 selector)
{
    GroundProbeLinkedCollisionResource *resource = entry->resources_00;
    s32 count = entry->count_0A;
    s32 slot;

    for (slot = 0; slot < count; resource++, slot++) {
        if (resource->selector_8E == selector) {
            return slot;
        }
    }
    return -1;
}

static inline s32 fn_802249CC_resolve(void *context, GroundProbeLinkedCollisionState *local,
                                      GroundProbeLinkedVec3f *positions,
                                      GroundProbeLinkedCollisionPoolEntry *entry)
{
    s32 result = 0;

    if (local->resource_index_2E < 0) {
        local->resource_index_2E = fn_802249CC_find(entry, local->resource_selector_2A);
    }
    if (local->resource_index_2E >= 0) {
        GroundProbeLinkedCollisionResource *base = &entry->resources_00[local->resource_index_2E];
        s16 link;
        s32 n;

        for (n = 0; n < base->link_count_8C; n++) {
            link = base->links_6C[n];
            result = ground_probe_node_tree(context, local, positions, &entry->resources_00[link]);
            if (result != 0) {
                local->resource_selector_2A = entry->resources_00[link].selector_8E;
                local->resource_index_2E = link;
                break;
            }
        }
    }
    return result;
}

s32 ground_probe_linked(void *context, GroundProbeLinkedVec3f *first,
                GroundProbeLinkedVec3f *second, GroundProbeLinkedCollisionState *state)
{
    GroundProbeLinkedCollisionState local;
    GroundProbeLinkedVec3Pair positions;
    GroundProbeLinkedCollisionPoolEntry *entry;
    s32 active;
    s32 index;
    s32 result;

    index = 0;
    local = *state;
    entry = collision_pool_table;
    active = collision_pools_registered;
    positions.first.x = first->x;
    positions.first.y = first->y;
    positions.first.z = first->z;
    positions.second.x = second->x;
    positions.second.y = second->y;
    positions.second.z = second->z;

    if (local.pool_selector_28 != 0xFFFF && local.resource_selector_2A != 0xFFFF) {
        if (local.pool_index_2C < 0) {
            result = 0;
            do {
                if (entry->resources_00 != 0) {
                    if (entry->selector_08 == local.pool_selector_28) {
                        local.pool_index_2C = index;
                        local.resource_index_2E = -1;
                        result = fn_802249CC_resolve(context, &local, &positions.first, entry);
                        break;
                    }
                    active--;
                }
                index++;
                entry++;
            } while (active > 0);
        } else {
            result = fn_802249CC_resolve(context, &local, &positions.first,
                                         &entry[local.pool_index_2C]);
        }
    }

    if (result != 0) {
        *state = local;
    }
    return result;
}
