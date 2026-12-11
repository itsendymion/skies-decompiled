typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundProbeNearestVec3f {
    f32 x;
    f32 y;
    f32 z;
} GroundProbeNearestVec3f;

typedef struct GroundProbeNearestCollisionState {
    GroundProbeNearestVec3f position_00;
    GroundProbeNearestVec3f normal_0C;
    GroundProbeNearestVec3f offset_18;
    u16 selector_24;
    u8 pad_26[4];
    u16 resource_selector_2A;
    u8 pad_2C[2];
    s16 slot_2E;
    u16 flags_30;
    s16 value_32;
} GroundProbeNearestCollisionState;

typedef struct GroundProbeNearestCollisionResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} GroundProbeNearestCollisionResource;

typedef struct GroundProbeNearestCollisionPoolEntry {
    GroundProbeNearestCollisionResource *resources_00;
    u8 pad_04[6];
    s16 count_0A;
    u8 pad_0C[4];
} GroundProbeNearestCollisionPoolEntry;

extern s32 ground_test_position(GroundProbeNearestCollisionResource *resource, GroundProbeNearestVec3f *point, GroundProbeNearestCollisionState *state);
extern s32 triangle_plane_height_at(f32 x, f32 z, GroundProbeNearestCollisionState *state, f32 *height);

s32 ground_probe_nearest(GroundProbeNearestCollisionPoolEntry *entry, GroundProbeNearestVec3f *point, GroundProbeNearestCollisionState *state)
{
    GroundProbeNearestCollisionResource *resource = entry->resources_00;
    s32 result = 0;
    s32 slot;
    GroundProbeNearestCollisionState work;
    GroundProbeNearestVec3f probe;
    f32 height;
    f32 best;
    f32 delta;

    if ((state->flags_30 & 1) != 0) {
        work.flags_30 = 1;
        probe.x = point->x;
        probe.y = point->y;
        probe.z = point->z;
        for (slot = 0; slot < entry->count_0A; slot++) {
            if (ground_test_position(resource, &probe, &work) != 0) {
                triangle_plane_height_at(probe.x, probe.z, &work, &height);
                if (result != 0) {
                    if (0.0f <= (delta = probe.y - height) && best > delta) {
                        best = delta;
                        state->position_00 = work.position_00;
                        state->normal_0C = work.normal_0C;
                        state->offset_18 = work.offset_18;
                        state->selector_24 = work.selector_24;
                        state->resource_selector_2A = resource->selector_8E;
                        state->slot_2E = slot;
                        state->value_32 = work.value_32;
                        point->y = height;
                    }
                } else {
                    if (0.0f <= (best = probe.y - height)) {
                        result = 1;
                        state->position_00 = work.position_00;
                        state->normal_0C = work.normal_0C;
                        state->offset_18 = work.offset_18;
                        state->selector_24 = work.selector_24;
                        state->resource_selector_2A = resource->selector_8E;
                        state->slot_2E = slot;
                        state->value_32 = work.value_32;
                        point->y = height;
                    }
                }
            }
            resource++;
        }
    } else {
        for (slot = 0; slot < entry->count_0A; slot++) {
            result = ground_test_position(resource, point, state);
            if (result == 1) {
                triangle_plane_height_at(point->x, point->z, state, &point->y);
                state->slot_2E = slot;
                state->resource_selector_2A = resource->selector_8E;
                break;
            }
            resource++;
        }
    }
    return result;
}
