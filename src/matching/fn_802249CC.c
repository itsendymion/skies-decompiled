typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f802249CC {
    f32 x, y, z;
} Vec3f802249CC;

typedef struct Vec3Pair802249CC {
    Vec3f802249CC first;
    Vec3f802249CC second;
} Vec3Pair802249CC;

typedef struct CollisionState802249CC {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} CollisionState802249CC;

typedef struct CollisionResource802249CC {
    u8 pad_00[0x6C];
    s16 links_6C[0x10];
    s16 link_count_8C;
    u16 selector_8E;
} CollisionResource802249CC;

typedef struct CollisionPoolEntry802249CC {
    CollisionResource802249CC *resources_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 count_0A;
    u8 pad_0C[4];
} CollisionPoolEntry802249CC;

extern s16 collision_pools_registered;
extern CollisionPoolEntry802249CC *collision_pool_table;
extern s32 ground_probe_node_tree(void *, CollisionState802249CC *, Vec3f802249CC *,
                       CollisionResource802249CC *);

static inline s16 fn_802249CC_find(CollisionPoolEntry802249CC *entry, u16 selector)
{
    CollisionResource802249CC *resource = entry->resources_00;
    s32 count = entry->count_0A;
    s32 slot;

    for (slot = 0; slot < count; resource++, slot++) {
        if (resource->selector_8E == selector) {
            return slot;
        }
    }
    return -1;
}

static inline s32 fn_802249CC_resolve(void *context, CollisionState802249CC *local,
                                      Vec3f802249CC *positions,
                                      CollisionPoolEntry802249CC *entry)
{
    s32 result = 0;

    if (local->resource_index_2E < 0) {
        local->resource_index_2E = fn_802249CC_find(entry, local->resource_selector_2A);
    }
    if (local->resource_index_2E >= 0) {
        CollisionResource802249CC *base = &entry->resources_00[local->resource_index_2E];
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

s32 ground_probe_linked(void *context, Vec3f802249CC *first,
                Vec3f802249CC *second, CollisionState802249CC *state)
{
    CollisionState802249CC local;
    Vec3Pair802249CC positions;
    CollisionPoolEntry802249CC *entry;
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
