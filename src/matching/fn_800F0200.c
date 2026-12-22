typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MapScreenIconColumnDrawTable {
    s16 entries[17];
} MapScreenIconColumnDrawTable;

typedef struct MapScreenIconColumnDrawTween {
    u8 pad_00[0x34];
} MapScreenIconColumnDrawTween;

typedef struct MapScreenIconColumnDrawState {
    u8 pad_000[0x1C];
    s32 index_01C;
    u8 pad_020[0x14];
    s16 current_034;
    s16 previous_036;
    u8 pad_038[0xD64];
    MapScreenIconColumnDrawTween tween_D9C;
    f32 height_DD0;
    u8 pad_DD4[0x0C];
    s32 count_DE0;
    u8 pad_DE4[0x14];
    void *fade_data_DF8;
} MapScreenIconColumnDrawState;

extern const MapScreenIconColumnDrawTable worldmap_icon_rows;
extern const MapScreenIconColumnDrawTable worldmap_icon_columns;

extern MapScreenIconColumnDrawState *worldmap_screen_state;

extern void *sprite_file_find_group(void *table, s32 index);
extern f32 text_object_draw(f32 x, f32 y, f32 left, f32 width, f32 height, u16 flags, void *object, u32 style, u32 mode);
extern void stepped_values_start_one(MapScreenIconColumnDrawTween *tween, u32 duration, s32 delay, f32 first, f32 second);

s32 map_screen_icon_column_draw(void)
{
    MapScreenIconColumnDrawTable rows;
    MapScreenIconColumnDrawTable columns;
    void *object;
    f32 left;

    rows = worldmap_icon_rows;
    columns = worldmap_icon_columns;
    object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 2);
    left = text_object_draw(0.0f, 0.0f, -3000.0f, 1.0f, 1.0f, 2, object, 0, -1);
    object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0x10);
    left = text_object_draw(0.0f, 0.0f, left, 1.0f, 1.0f, 2, object, 0, -1);
    object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, 0x11);
    left = text_object_draw(0.0f, 0.0f, left, 1.0f, 1.0f, 2, object, 0, -1);
    if (worldmap_screen_state->index_01C < 0x10) {
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, rows.entries[worldmap_screen_state->index_01C]);
        left = text_object_draw(0.0f, 0.0f, left, 1.0f, 1.0f, 2, object, 0, -1);
        if (worldmap_screen_state->index_01C != worldmap_screen_state->previous_036) {
            worldmap_screen_state->current_034 = worldmap_screen_state->previous_036;
            worldmap_screen_state->previous_036 = worldmap_screen_state->index_01C;
            stepped_values_start_one(&worldmap_screen_state->tween_D9C, 10, 0, 1.0f, 0.0f);
        }
        if (worldmap_screen_state->count_DE0 > 0) {
            object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, rows.entries[worldmap_screen_state->current_034]);
            left = text_object_draw(0.0f, 0.0f, left, 1.0f, worldmap_screen_state->height_DD0, 2, object, 0, -1);
        }
    }
    if (worldmap_screen_state->index_01C < 0x10 && worldmap_screen_state->index_01C != 0xF) {
        object = sprite_file_find_group(worldmap_screen_state->fade_data_DF8, columns.entries[worldmap_screen_state->index_01C]);
        text_object_draw(0.0f, 0.0f, left, 1.0f, 1.0f, 2, object, 0, -1);
    }
    return -1;
}
