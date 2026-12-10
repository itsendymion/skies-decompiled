typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f80224D08 {
    f32 x, y, z;
} Vec3f80224D08;

typedef struct Vec3Pair80224D08 {
    Vec3f80224D08 first;
    Vec3f80224D08 second;
} Vec3Pair80224D08;

typedef struct CollisionState80224D08 {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} CollisionState80224D08;

typedef struct CollisionPoolEntry80224D08 {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    u8 pad_0A[6];
} CollisionPoolEntry80224D08;

typedef struct CollisionPoolScan80224D08 {
    CollisionPoolEntry80224D08 *entry;
    s32 active;
} CollisionPoolScan80224D08;

extern s16 collision_pools_registered;
extern CollisionPoolEntry80224D08 *collision_pool_table;
extern s32 ground_probe_pool_state(void *, CollisionState80224D08 *, Vec3f80224D08 *,
                       CollisionPoolEntry80224D08 *);

s32 ground_probe_segment(void *context, Vec3f80224D08 *first,
                Vec3f80224D08 *second, CollisionState80224D08 *state)
{
    CollisionState80224D08 local;
    Vec3Pair80224D08 positions;
    CollisionPoolScan80224D08 scan;
    s32 index;
    s16 invalid;
    s32 result;

    index = 0;
    local = *state;
    positions.first.x = first->x;
    positions.first.y = first->y;
    positions.first.z = first->z;
    positions.second.x = second->x;
    positions.second.y = second->y;
    positions.second.z = second->z;
    scan.entry = collision_pool_table;
    scan.active = collision_pools_registered;

    if (local.pool_selector_28 == 0xFFFF) {
        result = 0;
        invalid = -1;
        do {
            if (scan.entry->allocation_00 != 0) {
                local.resource_index_2E = invalid;
                result = ground_probe_pool_state(context, &local, &positions.first,
                                     scan.entry);
                if (result != 0) {
                    local.pool_selector_28 = scan.entry->selector_08;
                    local.pool_index_2C = index;
                    break;
                }
                scan.active--;
            }
            index++;
            scan.entry++;
        } while (scan.active > 0);
    } else if (local.pool_index_2C < 0) {
        result = 0;
        do {
            if (scan.entry->allocation_00 != 0) {
                if (scan.entry->selector_08 == local.pool_selector_28) {
                    local.pool_index_2C = index;
                    local.resource_index_2E = -1;
                    result = ground_probe_pool_state(context, &local, &positions.first,
                                         scan.entry);
                    break;
                }
                scan.active--;
            }
            index++;
            scan.entry++;
        } while (scan.active > 0);
    } else {
        result = ground_probe_pool_state(context, &local, &positions.first,
                            &collision_pool_table[local.pool_index_2C]);
    }

    if (result != 0) {
        *state = local;
    }
    return result;
}
