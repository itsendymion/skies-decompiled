typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct WorldmapScreenDrawTween {
    u8 pad_00[0x34];
} WorldmapScreenDrawTween;

typedef struct WorldmapScreenDrawFade {
    WorldmapScreenDrawTween tween_00;
    f32 alpha_34;
    u8 pad_38[0xC];
    s32 count_44;
    u8 pad_48[8];
} WorldmapScreenDrawFade;

typedef struct WorldmapScreenDrawMap {
    s32 route_00;
    u8 pad_004[8];
    s32 x_0C;
    s32 y_10;
    u8 pad_014[8];
    s32 index_1C;
    u8 pad_020[0xC];
    s16 mode_2C;
    u8 pad_02E[2];
    s32 selected_30;
    u8 pad_034[0xC28];
    WorldmapScreenDrawFade fades_C5C[5];
    u8 pad_DEC[4];
    void *tile_data_DF0;
    void *icon_data_DF4;
    void *fade_data_DF8;
} WorldmapScreenDrawMap;

extern WorldmapScreenDrawMap *worldmap_screen_state;

extern s32 worldmap_cell_state_masked_at(s32 route, f32 x, f32 y);
extern void stepped_values_advance_four(void *descriptor);
extern void *sprite_file_find_group(void *table, s32 index);
extern f32 text_object_draw(u16 flags, void *object, u32 style, u32 mode, f32 x, f32 y, f32 left, f32 width, f32 height);
extern s32 route_camera_marker_grid_draw(void);
extern s32 map_screen_icon_column_draw(void);
extern void route_marker_draw_coordinator(void);
extern s32 worldmap_hotspot_hit_test(f32 x, f32 y);
extern void map_screen_location_label(s32 index);
extern void stepped_values_start_one(WorldmapScreenDrawTween *tween, u32 duration, s32 delay, f32 first, f32 second);

/* Draws the 8x10 tile grid front to back, returning the depth after the last tile. */
static inline f32 fn_800EDFA8_draw_tiles(f32 depth)
{
    s16 i;
    s16 j;
    void *object;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            object = sprite_file_find_group(worldmap_screen_state->tile_data_DF0, 0);
            depth = text_object_draw(0xA000, object, 0, -1, (f32)(j * 64), (f32)(i * 64), depth, 1.0f, 1.0f);
        }
    }
    return depth;
}

void worldmap_screen_draw(void)
{
    s16 i;
    void *object;
    s32 selected;
    f32 y;
    f32 x;
    f32 depth;
    f32 cursor_depth;
    f32 alpha;
    f32 box_alpha;
    f32 text_alpha;

    worldmap_screen_state->index_1C = worldmap_cell_state_masked_at(worldmap_screen_state->route_00, (f32)worldmap_screen_state->x_0C, (f32)worldmap_screen_state->y_10);
    for (i = 0; i < 5; i++) {
        stepped_values_advance_four(&worldmap_screen_state->fades_C5C[i]);
    }
    depth = fn_800EDFA8_draw_tiles(-10000.0f);
    object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0);
    text_object_draw(0x2003, object, 0, -1, 0.0f, 0.0f, -8000.0f, 1.0f, 1.0f);
    if (route_camera_marker_grid_draw() != 0) {
        object = sprite_file_find_group(worldmap_screen_state->icon_data_DF4, 0);
        depth = text_object_draw(1, object, 0, -1, 0.0f, 0.0f, -4000.0f, 1.0f, 1.0f);
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 1);
        text_object_draw(2, object, 0, -1, 0.0f, 0.0f, depth, 1.0f, 1.0f);
        map_screen_icon_column_draw();
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0x22);
        depth = text_object_draw(3, object, 2, -1, 0.0f, 0.0f, -2000.0f, 1.0f, 1.0f);
        object = sprite_file_find_group(worldmap_screen_state->icon_data_DF4, 1);
        text_object_draw(1, object, 0, -1, 0.0f, 0.0f, depth, 1.0f, 1.0f);
        route_marker_draw_coordinator();
        selected = worldmap_hotspot_hit_test((f32)worldmap_screen_state->x_0C, (f32)worldmap_screen_state->y_10);
        if (selected != -1) {
            map_screen_location_label(selected);
            worldmap_screen_state->selected_30 = selected;
        } else if (worldmap_screen_state->fades_C5C[2].count_44 > 0) {
            map_screen_location_label(worldmap_screen_state->selected_30);
        }
        x = (f32)(worldmap_screen_state->x_0C - 0x23);
        y = (f32)(worldmap_screen_state->y_10 - 0x1D);
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0x26);
        cursor_depth = text_object_draw(0x8002, object, 0, -1, x, y, -100.0f, 1.0f, 1.0f);
        x += 15.0f;
        y += 9.0f;
        alpha = worldmap_screen_state->fades_C5C[0].alpha_34;
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0x25);
        text_object_draw(0x8002, object, 0, -1, x, y, cursor_depth, 1.0f, alpha);
        box_alpha = worldmap_screen_state->fades_C5C[2].alpha_34;
        text_alpha = worldmap_screen_state->fades_C5C[3].alpha_34;
        switch (worldmap_screen_state->mode_2C) {
        case 1:
            stepped_values_start_one(&worldmap_screen_state->fades_C5C[2].tween_00, 6, 0, box_alpha, 0.7f);
            stepped_values_start_one(&worldmap_screen_state->fades_C5C[3].tween_00, 6, 0, text_alpha, 1.0f);
            worldmap_screen_state->mode_2C = 0;
            break;
        case 2:
            stepped_values_start_one(&worldmap_screen_state->fades_C5C[2].tween_00, 6, 0, box_alpha, 0.0f);
            stepped_values_start_one(&worldmap_screen_state->fades_C5C[3].tween_00, 6, 0, text_alpha, 0.0f);
            worldmap_screen_state->mode_2C = 0;
            break;
        }
    }
}
