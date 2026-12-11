typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GroundProbePoolStateState {
    u8 pad_00[0x2A];
    u16 selector_2A;
    u8 pad_2C[2];
    s16 resource_index_2E;
    u16 flags_30;
} GroundProbePoolStateState;

typedef struct GroundProbePoolStateResource {
    u8 pad_00[0x6C];
    s16 child_indices_6C[16];
    s16 child_count_8C;
    u16 selector_8E;
} GroundProbePoolStateResource;

typedef struct GroundProbePoolStatePoolEntry {
    GroundProbePoolStateResource *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 resource_count_0A;
    u32 field_0C;
} GroundProbePoolStatePoolEntry;

extern s32 ground_probe_pool_segment(void *arg0, GroundProbePoolStateState *state, void *arg2,
                       GroundProbePoolStatePoolEntry *entry);
extern s32 ground_probe_node_tree(void *arg0, GroundProbePoolStateState *state, void *arg2,
                       GroundProbePoolStateResource *resource);

s32 ground_probe_pool_state(void *arg0, GroundProbePoolStateState *state, void *arg2,
                GroundProbePoolStatePoolEntry *entry)
{
    GroundProbePoolStateResource *resource;
    s32 result;
    s32 index;
    s16 selected_index;
    s16 resolved_index;
    s16 child_index;
    s32 child;

    if (state->selector_2A == 0xFFFF) {
        result = ground_probe_pool_segment(arg0, state, arg2, entry);
    } else {
        if (state->resource_index_2E < 0) {
            GroundProbePoolStateResource *cursor;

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
            result = ground_probe_node_tree(arg0, state, arg2, resource);
        }

        if (result == 0 && state->resource_index_2E >= 0 &&
            (state->flags_30 & 2) == 0) {
            child = 0;
            while (child < resource->child_count_8C) {
                child_index = resource->child_indices_6C[child];
                result = ground_probe_node_tree(arg0, state, arg2,
                                     &entry->allocation_00[child_index]);
                if (result != 0) {
                    state->selector_2A = entry->allocation_00[child_index].selector_8E;
                    state->resource_index_2E = child_index;
                    break;
                }
                child++;
            }
        }
    }

    return result;
}
