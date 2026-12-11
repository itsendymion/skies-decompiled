typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct GroundSnapPointSurfaceIdQuery {
    f32 x;
    f32 y;
    f32 z;
} GroundSnapPointSurfaceIdQuery;

typedef struct GroundSnapPointSurfaceIdResult {
    f32 x;
    f32 y;
    f32 z;
    f32 value_0C;
    f32 value_10;
    s16 status_14;
    s16 status_16;
    u8 pad_18[6];
    u16 selector_1E;
    u8 pad_20[2];
    u16 selector_22;
} GroundSnapPointSurfaceIdResult;

extern f32 lbl_8034AA88;
extern s32 ground_heights_above_below(u32 selector, GroundSnapPointSurfaceIdResult *result, s32 count);

s32 ground_snap_point_surface_id(GroundSnapPointSurfaceIdQuery *query) {
    GroundSnapPointSurfaceIdResult result;
    u32 selector = -1;
    f32 value;

    result.x = query->x;
    result.y = query->y;
    result.z = query->z;
    result.y = result.y + lbl_8034AA88;

    if (ground_heights_above_below(0xFFFF, &result, 1) == 1) {
        if (result.status_16 != 0) {
            selector = result.selector_22;
            value = result.value_10;
        } else if (result.status_14 != 0) {
            selector = result.selector_1E;
            value = result.value_0C;
        }
    }

    if (selector != -1) {
        query->y = value;
    }
    return selector;
}
