typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundProbePoolSegmentVec3f {
    f32 x;
    f32 y;
    f32 z;
} GroundProbePoolSegmentVec3f;

typedef struct GroundProbePoolSegmentCollisionResource {
    u8 pad_00[0x8E];
    u16 selector_8E;
} GroundProbePoolSegmentCollisionResource;

typedef struct GroundProbePoolSegmentCollisionPoolEntry {
    GroundProbePoolSegmentCollisionResource *resources_00;
    u8 pad_04[6];
    s16 count_0A;
    u8 pad_0C[4];
} GroundProbePoolSegmentCollisionPoolEntry;

typedef struct GroundProbePoolSegmentCollisionRef {
    u8 pad_00[0x2A];
    u16 resource_selector_2A;
    u8 pad_2C[2];
    s16 slot_2E;
} GroundProbePoolSegmentCollisionRef;

extern s32 ground_probe_node_tree(GroundProbePoolSegmentVec3f *hit, GroundProbePoolSegmentCollisionRef *ref, GroundProbePoolSegmentVec3f *point, GroundProbePoolSegmentCollisionResource *resource);

s32 ground_probe_pool_segment(GroundProbePoolSegmentVec3f *out, GroundProbePoolSegmentCollisionRef *ref, GroundProbePoolSegmentVec3f *point, GroundProbePoolSegmentCollisionPoolEntry *entry)
{
    GroundProbePoolSegmentCollisionResource *resource = entry->resources_00;
    GroundProbePoolSegmentVec3f hit;
    f32 best;
    f32 distance;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 result = 0;
    s32 slot;
    s32 hits = 0;

    for (slot = 0; slot < entry->count_0A; slot++) {
        result = ground_probe_node_tree(&hit, ref, point, resource);
        if (result == 1) {
            dx = point->x - hit.x;
            dy = point->y - hit.y;
            dz = point->z - hit.z;
            distance = dx * dx + dy * dy + dz * dz;
            if (hits == 0 || best > distance) {
                ref->slot_2E = slot;
                best = distance;
                ref->resource_selector_2A = resource->selector_8E;
                out->x = hit.x;
                out->y = hit.y;
                out->z = hit.z;
            }
            hits++;
        }
        resource++;
    }
    return result;
}
