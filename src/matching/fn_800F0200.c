typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800F0200Table {
    s16 entries[17];
} Fn800F0200Table;

typedef struct Fn800F0200Tween {
    u8 pad_00[0x34];
} Fn800F0200Tween;

typedef struct Fn800F0200State {
    u8 pad_000[0x1C];
    s32 index_01C;
    u8 pad_020[0x14];
    s16 current_034;
    s16 previous_036;
    u8 pad_038[0xD64];
    Fn800F0200Tween tween_D9C;
    f32 height_DD0;
    u8 pad_DD4[0x0C];
    s32 count_DE0;
    u8 pad_DE4[0x14];
    void *fade_data_DF8;
} Fn800F0200State;

extern const Fn800F0200Table lbl_802B1E58;
extern const Fn800F0200Table lbl_802B1E7C;

extern Fn800F0200State *worldmap_screen_state;

extern void *sprite_file_find_group(void *table, s32 index);
extern f32 text_object_draw(f32 x, f32 y, f32 left, f32 width, f32 height, u16 flags, void *object, u32 style, u32 mode);
extern void stepped_values_start_one(Fn800F0200Tween *tween, u32 duration, s32 delay, f32 first, f32 second);

s32 map_screen_icon_column_draw(void)
{
    Fn800F0200Table rows;
    Fn800F0200Table columns;
    void *object;
    f32 left;

    rows = lbl_802B1E58;
    columns = lbl_802B1E7C;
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
