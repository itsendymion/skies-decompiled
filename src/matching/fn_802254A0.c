typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;

typedef struct GroundFloorPositionCollisionState {
    u8 pad_00[0x28];
    u16 pool_selector_28;
    u16 resource_selector_2A;
    s16 pool_index_2C;
    s16 resource_index_2E;
    u16 flags_30;
    u16 pad_32;
} GroundFloorPositionCollisionState;

typedef struct GroundFloorPositionCollisionPoolEntry {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    u8 pad_0A[6];
} GroundFloorPositionCollisionPoolEntry;

extern s16 collision_pools_registered;
extern GroundFloorPositionCollisionPoolEntry *collision_pool_table;
extern int ground_floor_pool_position(GroundFloorPositionCollisionPoolEntry *entry,
                       void *position, GroundFloorPositionCollisionState *state);

int ground_floor_position(void *position, GroundFloorPositionCollisionState *state)
{
    s16 invalid;
    GroundFloorPositionCollisionState local;
    int active;
    GroundFloorPositionCollisionPoolEntry *entry;
    s16 index;
    int result;

    index = 0;
    local = *state;
    entry = collision_pool_table;
    active = collision_pools_registered;
    if (local.pool_selector_28 == 0xFFFF) {
        result = 0;
        invalid = -1;
        do {
            if (entry->allocation_00 != 0) {
                local.resource_index_2E = invalid;
                result = ground_floor_pool_position(entry, position, &local);
                if (result != 0) {
                    local.pool_selector_28 = entry->selector_08;
                    local.pool_index_2C = index;
                    break;
                }
                active--;
            }
            index++;
            entry++;
        } while (active > 0);
    } else if (local.pool_index_2C < 0) {
        result = 0;
        do {
            if (entry->allocation_00 != 0) {
                if (entry->selector_08 == local.pool_selector_28) {
                    local.pool_index_2C = index;
                    local.resource_index_2E = -1;
                    result = ground_floor_pool_position(entry, position, &local);
                    break;
                }
                active--;
            }
            index++;
            entry++;
        } while (active > 0);
    } else {
        entry += local.pool_index_2C;
        if (entry->allocation_00 != 0) {
            result = ground_floor_pool_position(entry, position, &local);
        } else {
            result = 0;
        }
    }

    if (result != 0) {
        *state = local;
    }
    return result;
}
