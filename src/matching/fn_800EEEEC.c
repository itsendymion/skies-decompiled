typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct WorldmapHotspotHitTestPoint {
    f32 x;
    f32 y;
} WorldmapHotspotHitTestPoint;

typedef struct WorldmapHotspotHitTestCamera {
    char pad_00[0x2C];
    s16 mode_2C;
    s16 hover_2E;
    char pad_30[0x2E4];
    u8 flags_314[0x20];
    WorldmapHotspotHitTestPoint points_334[0x1D];
} WorldmapHotspotHitTestCamera;

extern WorldmapHotspotHitTestCamera *worldmap_screen_state;
extern const f32 lbl_803498F4;
extern const f32 lbl_803498F8;

s32 worldmap_hotspot_hit_test(f32 x, f32 y)
{
    s32 i;
    s32 state;
    f32 right;
    f32 bottom;
    f32 offset;
    f32 py;
    f32 px;
    f32 left;
    f32 top;

    left = x - lbl_803498F4;
    top = y - lbl_803498F4;
    right = 32.0f + left;
    bottom = 32.0f + top;
    offset = lbl_803498F8;
    for (i = 0; i < 0x1D; i++) {
        px = worldmap_screen_state->points_334[i].x;
        py = worldmap_screen_state->points_334[i].y;
        py -= offset;
        if (px > left && px < right && py > top && py < bottom) {
            state = worldmap_screen_state->flags_314[i];
            if (state == 1) {
                if (worldmap_screen_state->hover_2E != 0) {
                    return i;
                }
                worldmap_screen_state->hover_2E = 1;
                worldmap_screen_state->mode_2C = 1;
                return i;
            }
        }
    }
    if (worldmap_screen_state->hover_2E == 1) {
        worldmap_screen_state->hover_2E = 0;
        worldmap_screen_state->mode_2C = 2;
    }
    return -1;
}
