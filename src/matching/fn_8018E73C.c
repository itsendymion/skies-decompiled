typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Fn8018E73CArgs {
    f32 depth_00;
    s16 x_04;
    s16 y_06;
    f32 alpha_08;
    f32 rgb_0C;
} Fn8018E73CArgs;

typedef struct Fn8018E73CObject {
    char pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    char pad_34[0xBC - 0x34];
    s32 *state_BC;
} Fn8018E73CObject;

extern const f32 lbl_8034B408;
extern const f32 lbl_8034B420;

extern f32 marker_frame_draw_large(Fn8018E73CArgs *args);
extern f32 marker_frame_draw_small_twin(Fn8018E73CArgs *args);
extern void marker_draw_mode2(Fn8018E73CArgs *args);
extern f32 marker_frame_draw_small(Fn8018E73CArgs *args);

/*
 * Draws the object marker at its truncated screen position and returns the
 * draw routine's f32 result. Mode 2 calls the void-declared forwarding
 * wrapper and, like unknown modes, falls off the end: retail returns
 * whatever f1 holds (the only caller discards the value). Retail never uses
 * f1 as scratch (standing allowance).
 */
f32 menu_node_draw_object_marker(Fn8018E73CObject *object)
{
    Fn8018E73CArgs args;
    s32 x;
    s32 y;
    s32 *state;

    x = (s32)object->x_2C;
    y = (s32)object->y_30;
    state = object->state_BC;
    args.depth_00 = lbl_8034B420;
    args.x_04 = x;
    args.y_06 = y;
    args.rgb_0C = args.alpha_08 = lbl_8034B408;
    switch (*state) {
    case 0:
        return marker_frame_draw_large(&args);
    case 1:
        return marker_frame_draw_small_twin(&args);
    case 2:
        marker_draw_mode2(&args);
        break;
    case 3:
        return marker_frame_draw_small(&args);
    }
}
