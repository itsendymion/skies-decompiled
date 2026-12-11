typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct GroundFloorInPoolRecord {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 resource_count_0A;
} GroundFloorInPoolRecord;

typedef struct GroundFloorInPoolResult {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    f32 value_0C;
    s16 valid_10;
    u16 selector_12;
    u16 pool_selector_14;
    u16 resource_selector_16;
    u16 pad_18;
} GroundFloorInPoolResult;

typedef struct GroundFloorInPoolState {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    u8 pad_0C[0x18];
    u16 selector_24;
    u8 pad_26[0x0A];
    u16 flags_30;
} GroundFloorInPoolState;

typedef struct GroundFloorInPoolResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} GroundFloorInPoolResource;

extern s32 ground_test_position(GroundFloorInPoolResource *resource, void *arg1,
                       GroundFloorInPoolState *state);
extern s32 triangle_plane_height_at(f32 x, f32 z, GroundFloorInPoolState *state, f32 *value);

void ground_floor_in_pool(GroundFloorInPoolRecord *record, GroundFloorInPoolResult *result,
                 s32 count)
{
    GroundFloorInPoolResource *resource;
    GroundFloorInPoolResult *current;
    GroundFloorInPoolState state;
    s32 result_valid;
    s32 resource_count;
    u16 pool_selector;
    f32 best_distance;
    f32 value;

    state.flags_30 = 1;
    pool_selector = record->selector_08;
    current = result;

    do {
        resource = (GroundFloorInPoolResource *)record->allocation_00;
        result_valid = current->valid_10;
        if (result_valid != 0) {
            best_distance = current->y_04 - current->value_0C;
        }
        resource_count = record->resource_count_0A;
        while (resource_count > 0) {
            if (ground_test_position(resource, current, &state) != 0 &&
                triangle_plane_height_at(current->x_00, current->z_08, &state, &value) != 0 &&
                current->y_04 > value) {
                f32 distance;

                distance = current->y_04 - value;
                if (result_valid == 0) {
                    current->value_0C = value;
                    result_valid = 1;
                    best_distance = distance;
                    current->valid_10 = 1;
                    current->selector_12 = state.selector_24;
                    current->resource_selector_16 = resource->selector_8E;
                    current->pool_selector_14 = pool_selector;
                } else if (best_distance > distance) {
                    current->value_0C = value;
                    best_distance = distance;
                    current->selector_12 = state.selector_24;
                    current->resource_selector_16 = resource->selector_8E;
                    current->pool_selector_14 = pool_selector;
                }
            }
            resource = (GroundFloorInPoolResource *)((u8 *)resource + 0x90);
            resource_count--;
        }
        current = (GroundFloorInPoolResult *)((u8 *)current + 0x18);
        count--;
    } while (count > 0);
}
