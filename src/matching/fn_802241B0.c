typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct GroundPoolScanHeightsRecord {
    void *allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 resource_count_0A;
} GroundPoolScanHeightsRecord;

typedef struct GroundPoolScanHeightsResult {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    f32 lower_value_0C;
    f32 upper_value_10;
    s16 lower_valid_14;
    s16 upper_valid_16;
    u16 lower_selector_18;
    u16 upper_selector_1A;
    u16 lower_pool_1C;
    u16 lower_resource_1E;
    u16 upper_pool_20;
    u16 upper_resource_22;
} GroundPoolScanHeightsResult;

typedef struct GroundPoolScanHeightsState {
    u8 pad_00[0x24];
    u16 selector_24;
    u8 pad_26[0x0A];
    u16 flags_30;
} GroundPoolScanHeightsState;

typedef struct GroundPoolScanHeightsResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} GroundPoolScanHeightsResource;

extern s32 ground_test_position(GroundPoolScanHeightsResource *resource, void *arg1,
                       GroundPoolScanHeightsState *state);
extern s32 triangle_plane_height_at(f32 x, f32 z, GroundPoolScanHeightsState *state, f32 *value);
extern f32 lbl_8034C5B0;

void ground_pool_scan_heights(GroundPoolScanHeightsRecord *record, GroundPoolScanHeightsResult *result,
                 s32 count)
{
    GroundPoolScanHeightsResource *resource;
    GroundPoolScanHeightsResult *current;
    GroundPoolScanHeightsState state;
    s32 upper_valid;
    s32 lower_valid;
    s32 resource_count;
    u16 pool_selector;
    f32 upper_distance;
    f32 lower_distance;

    state.flags_30 = 0;
    pool_selector = record->selector_08;
    current = result;

    do {
        lower_valid = current->lower_valid_14;
        resource = (GroundPoolScanHeightsResource *)record->allocation_00;
        if (lower_valid != 0) {
            lower_distance = current->lower_value_0C - current->y_04;
        }
        upper_valid = current->upper_valid_16;
        if (upper_valid != 0) {
            upper_distance = current->y_04 - current->upper_value_10;
        }
        resource_count = record->resource_count_0A;
        while (resource_count > 0) {
            f32 value;

            if (ground_test_position(resource, current, &state) != 0 &&
                triangle_plane_height_at(current->x_00, current->z_08, &state, &value) != 0) {
                f32 distance;

                distance = current->y_04 - value;
                if (lbl_8034C5B0 <= distance) {
                    if (upper_valid == 0) {
                        current->upper_value_10 = value;
                        upper_distance = distance;
                        upper_valid = 1;
                        current->upper_valid_16 = 1;
                        current->upper_selector_1A = state.selector_24;
                        current->upper_resource_22 = resource->selector_8E;
                        current->upper_pool_20 = pool_selector;
                    } else if (upper_distance > distance) {
                        current->upper_value_10 = value;
                        upper_distance = distance;
                        current->upper_selector_1A = state.selector_24;
                        current->upper_resource_22 = resource->selector_8E;
                        current->upper_pool_20 = pool_selector;
                    }
                } else {
                    distance = -distance;
                    if (lower_valid == 0) {
                        current->lower_value_0C = value;
                        lower_distance = distance;
                        lower_valid = 1;
                        current->lower_valid_14 = 1;
                        current->lower_selector_18 = state.selector_24;
                        current->lower_resource_1E = resource->selector_8E;
                        current->lower_pool_1C = pool_selector;
                    } else if (lower_distance > distance) {
                        current->lower_value_0C = value;
                        lower_distance = distance;
                        current->lower_selector_18 = state.selector_24;
                        current->lower_resource_1E = resource->selector_8E;
                        current->lower_pool_1C = pool_selector;
                    }
                }
            }
            resource = (GroundPoolScanHeightsResource *)((u8 *)resource + 0x90);
            resource_count--;
        }
        count--;
        current = (GroundPoolScanHeightsResult *)((u8 *)current + 0x24);
    } while (count > 0);
}
