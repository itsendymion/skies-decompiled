typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GroundFloorNamedMeshCollisionState {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} GroundFloorNamedMeshCollisionState;

typedef struct GroundFloorNamedMeshResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} GroundFloorNamedMeshResource;

typedef struct GroundFloorNamedMeshPoolEntry {
    GroundFloorNamedMeshResource *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 resource_count_0A;
    u32 field_0C;
} GroundFloorNamedMeshPoolEntry;

extern s16 collision_pools_registered;
extern GroundFloorNamedMeshPoolEntry *collision_pool_table;
extern s32 ground_test_position(GroundFloorNamedMeshResource *resource, void *position,
                       GroundFloorNamedMeshCollisionState *state);
extern s32 triangle_plane_height_at(GroundFloorNamedMeshCollisionState *state, void *position,
                       float x, float z);

static inline s16 find_resource_index(GroundFloorNamedMeshPoolEntry *entry,
                                      u16 resource_selector)
{
    GroundFloorNamedMeshResource *cursor;
    s32 index;

    index = 0;
    cursor = entry->allocation_00;
    for (; index < entry->resource_count_0A; index++) {
        if (cursor->selector_8E == resource_selector) {
            return (s16)index;
        }
        cursor++;
    }
    return -1;
}

s32 ground_floor_named_mesh(void *position, GroundFloorNamedMeshCollisionState *state,
                u32 pool_selector, u16 resource_selector)
{
    GroundFloorNamedMeshCollisionState local;
    GroundFloorNamedMeshPoolEntry *entry;
    GroundFloorNamedMeshResource *allocation;
    s16 pool_index;
    s16 resource_index;
    s32 result;
    s32 active;

    result = 0;
    pool_index = 0;
    local.flags_30 = state->flags_30;
    entry = collision_pool_table;
    active = collision_pools_registered;

    if ((u16)pool_selector == 0xFFFF) {
        do {
            allocation = entry->allocation_00;
            if (allocation != 0) {
                resource_index = find_resource_index(entry,
                                                      resource_selector);
                if (resource_index >= 0) {
                    result = ground_test_position(&allocation[resource_index],
                                         position, &local);
                    if (result != 0) {
                        pool_selector = entry->selector_08;
                    }
                    break;
                }
                active--;
            }
            pool_index++;
            entry++;
        } while (active > 0);
    } else {
        do {
            allocation = entry->allocation_00;
            if (allocation != 0 &&
                (u16)pool_selector == entry->selector_08) {
                resource_index = find_resource_index(entry,
                                                      resource_selector);
                if (resource_index >= 0) {
                    result = ground_test_position(&allocation[resource_index],
                                         position, &local);
                }
                break;
            }
            pool_index++;
            entry++;
        } while (active > 0);
    }

    if (result != 0) {
        triangle_plane_height_at(&local, (u8 *)position + 4,
                    *(float *)position,
                    *(float *)((u8 *)position + 8));
        *state = local;
        state->resource_selector_2A = resource_selector;
        state->pool_selector_28 = pool_selector;
        state->pool_index_2C = pool_index;
        state->resource_index_2E = resource_index;
    }
    return result;
}
