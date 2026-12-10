typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f80224674 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f80224674;

typedef struct CollisionResource80224674 {
    u8 pad_00[0x8E];
    u16 selector_8E;
} CollisionResource80224674;

typedef struct CollisionPoolEntry80224674 {
    CollisionResource80224674 *resources_00;
    u8 pad_04[6];
    s16 count_0A;
    u8 pad_0C[4];
} CollisionPoolEntry80224674;

typedef struct CollisionRef80224674 {
    u8 pad_00[0x2A];
    u16 resource_selector_2A;
    u8 pad_2C[2];
    s16 slot_2E;
} CollisionRef80224674;

extern s32 ground_probe_node_tree(Vec3f80224674 *hit, CollisionRef80224674 *ref, Vec3f80224674 *point, CollisionResource80224674 *resource);

s32 ground_probe_pool_segment(Vec3f80224674 *out, CollisionRef80224674 *ref, Vec3f80224674 *point, CollisionPoolEntry80224674 *entry)
{
    CollisionResource80224674 *resource = entry->resources_00;
    Vec3f80224674 hit;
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
