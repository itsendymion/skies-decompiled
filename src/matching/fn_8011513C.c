typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct FieldShipPushAxesObject {
    u8 pad_000[0x44];
    Vec3 rotation_044;
    u8 pad_050[0x7c];
    Vec3 axis_0cc;
    Vec3 axis_0d8;
} FieldShipPushAxesObject;

typedef struct FieldShipPushAxesResourceState {
    u8 pad_000[8];
    u32 resource_id_008;
} FieldShipPushAxesResourceState;

extern FieldShipPushAxesResourceState floor_mesh_id_pair;
extern s8 script_byte_variables[];
extern f32 bridge_ship_records[];
extern const f32 lbl_80349DE8;
extern const f32 lbl_80349DF8;
extern const f32 lbl_80349E0C;

extern void ground_probe_state_init(s32 first, u16 second, void *record);
extern void rotation_turn_fixed_pair_reversed(Vec3 *first, Vec3 *second, Vec3 *rotation);
extern void vector_cross_product(Vec3 *first, Vec3 *second, Vec3 *out);
extern f32 vector_normalise(Vec3 *vector);
extern s32 ground_probe_segment(Vec3 *hit, Vec3 *start, Vec3 *end, void *query);
extern f32 vector_dot_product(Vec3 *first, Vec3 *second);

#define BUILD_BOUNDS()                                                        \
    do {                                                                      \
        probe_start.x = position->x - half.x;                                 \
        probe_start.y = position->y - half.y;                                 \
        probe_start.z = position->z - half.z;                                 \
        probe_end.x = position->x + half.x;                                   \
        probe_end.y = position->y + half.y;                                   \
        probe_end.z = position->z + half.z;                                   \
    } while (0)

#define BUILD_REVERSED_BOUNDS()                                               \
    do {                                                                      \
        probe_start.x = position->x + half.x;                                 \
        probe_start.y = position->y + half.y;                                 \
        probe_start.z = position->z + half.z;                                 \
        probe_end.x = position->x - half.x;                                   \
        probe_end.y = position->y - half.y;                                   \
        probe_end.z = position->z - half.z;                                   \
    } while (0)

#define TRY_PLUS_SIDE(mark_side, comparison, first_bound, second_bound)       \
    do {                                                                      \
        if (ground_probe_segment(&hit, first_bound, second_bound, query) != 0) {        \
            delta.x = hit.x - (position->x + extent.x);                       \
            delta.y = hit.y - (position->y + extent.y);                       \
            delta.z = hit.z - (position->z + extent.z);                       \
            if (lbl_80349DF8 > vector_dot_product(&delta, comparison)) {             \
                position->x = hit.x - extent.x;                               \
                position->y = hit.y - extent.y;                               \
                position->z = hit.z - extent.z;                               \
                if (mark_side) {                                              \
                    side_resolved = 1;                                        \
                }                                                             \
                resolved = 1;                                                 \
            }                                                                 \
        }                                                                     \
    } while (0)

#define TRY_MINUS_SIDE(mark_side, comparison, first_bound, second_bound)      \
    do {                                                                      \
        if (side_resolved == 0) {                                             \
            if (ground_probe_segment(&hit, first_bound, second_bound, query) != 0) {    \
                delta.x = position->x - extent.x - hit.x;                     \
                delta.y = position->y - extent.y - hit.y;                     \
                delta.z = position->z - extent.z - hit.z;                     \
                if (lbl_80349DF8 > vector_dot_product(&delta, comparison)) {         \
                    position->x = hit.x + extent.x;                           \
                    position->y = hit.y + extent.y;                           \
                    position->z = hit.z + extent.z;                           \
                    if (mark_side) {                                          \
                        side_resolved = 1;                                    \
                    }                                                         \
                    resolved = 1;                                             \
                }                                                             \
            }                                                                 \
        }                                                                     \
    } while (0)

s32 field_ship_push_axes(Vec3 *position, FieldShipPushAxesObject *object)
{
    u8 query[0x40];
    Vec3 probe_start;
    Vec3 probe_end;
    Vec3 hit;
    Vec3 delta;
    Vec3 extent;
    Vec3 half;
    f32 extent_scale;
    f32 half_scale;
    s32 resolved;
    s32 side_resolved;
    u32 resource_id;

    resource_id = floor_mesh_id_pair.resource_id_008;
    if (resource_id >= 0xffff) {
        return 0;
    }

    ground_probe_state_init(0, (u16)resource_id, query);
    rotation_turn_fixed_pair_reversed(&object->axis_0cc, &object->axis_0d8,
                &object->rotation_044);
    vector_cross_product(&object->axis_0cc, &object->axis_0d8, &extent);
    vector_normalise(&extent);

    extent_scale = bridge_ship_records[(s32)script_byte_variables[6] * 8];
    half_scale = lbl_80349E0C * extent_scale + lbl_80349DE8;
    extent_scale += lbl_80349E0C;
    side_resolved = 0;
    resolved = 0;

    half.x = extent.x * half_scale;
    half.y = extent.y * half_scale;
    half.z = extent.z * half_scale;
    extent.x *= extent_scale;
    extent.y *= extent_scale;
    extent.z *= extent_scale;
    BUILD_BOUNDS();
    TRY_PLUS_SIDE(1, &extent, &probe_start, &probe_end);
    TRY_MINUS_SIDE(0, &extent, &probe_end, &probe_start);

    half.x = object->axis_0d8.x * half_scale;
    half.y = object->axis_0d8.y * half_scale;
    half.z = object->axis_0d8.z * half_scale;
    extent.x = object->axis_0d8.x * extent_scale;
    extent.y = object->axis_0d8.y * extent_scale;
    extent.z = object->axis_0d8.z * extent_scale;
    side_resolved = 0;
    BUILD_REVERSED_BOUNDS();
    TRY_MINUS_SIDE(1, &extent, &probe_start, &probe_end);
    if (side_resolved == 0) {
        TRY_PLUS_SIDE(0, &extent, &probe_end, &probe_start);
    }

    half.x = object->axis_0cc.x * half_scale;
    half.y = object->axis_0cc.y * half_scale;
    half.z = object->axis_0cc.z * half_scale;
    extent.x = object->axis_0cc.x * extent_scale;
    extent.y = object->axis_0cc.y * extent_scale;
    extent.z = object->axis_0cc.z * extent_scale;
    side_resolved = 0;
    BUILD_BOUNDS();
    TRY_PLUS_SIDE(1, &extent, &probe_start, &probe_end);
    TRY_MINUS_SIDE(0, &half, &probe_end, &probe_start);

    return resolved;
}
