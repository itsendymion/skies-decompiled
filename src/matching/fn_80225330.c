typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct State80225330 {
    u8 pad_00[0x2A];
    u16 selector_2A;
    u8 pad_2C[2];
    s16 resource_index_2E;
    u16 flags_30;
} State80225330;

typedef struct Resource80225330 {
    u8 pad_00[0x6C];
    s16 child_indices_6C[16];
    s16 child_count_8C;
    u16 selector_8E;
} Resource80225330;

typedef struct PoolEntry80225330 {
    Resource80225330 *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 resource_count_0A;
    u32 field_0C;
} PoolEntry80225330;

extern s32 ground_probe_nearest(PoolEntry80225330 *entry, void *position,
                       State80225330 *state);
extern s32 ground_test_position(Resource80225330 *resource, void *position,
                       State80225330 *state);
extern s32 triangle_plane_height_at(State80225330 *state, void *position,
                       float x, float z);

s32 ground_floor_pool_position(PoolEntry80225330 *entry, void *position,
                State80225330 *state)
{
    Resource80225330 *resource;
    s32 result;
    s32 index;
    s16 selected_index;
    s16 resolved_index;
    s16 child_index;
    s32 child;

    if (state->selector_2A == 0xFFFF) {
        return ground_probe_nearest(entry, position, state);
    } else {
        if (state->resource_index_2E < 0) {
            Resource80225330 *cursor;

            index = 0;
            cursor = entry->allocation_00;
            for (; index < entry->resource_count_0A; index++) {
                if (cursor->selector_8E == state->selector_2A) {
                    resolved_index = (s16)index;
                    goto index_done;
                }
                cursor++;
            }
            resolved_index = -1;
        index_done:
            state->resource_index_2E = resolved_index;
        }

        selected_index = state->resource_index_2E;
        if (selected_index < 0) {
            result = 0;
        } else {
            resource = &entry->allocation_00[selected_index];
            result = ground_test_position(resource, position, state);
        }

        if (result == 0) {
            if (state->resource_index_2E >= 0 &&
                (state->flags_30 & 2) == 0) {
                child = 0;
                while (child < resource->child_count_8C) {
                    child_index = resource->child_indices_6C[child];
                    result = ground_test_position(
                        &entry->allocation_00[child_index], position, state);
                    if (result != 0) {
                        state->selector_2A =
                            entry->allocation_00[child_index].selector_8E;
                        state->resource_index_2E = child_index;
                        break;
                    }
                    child++;
                }
                if (result == 0) {
                    return 0;
                }
                goto collision_found;
            }
        }

        if (result == 0) {
            return 0;
        }

    collision_found:
        return triangle_plane_height_at(state, (u8 *)position + 4,
                           *(float *)position,
                           *(float *)((u8 *)position + 8));
    }
}
