typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MapScreenLocationLabelLabel {
    s16 cells;
    const char *text;
} MapScreenLocationLabelLabel;

typedef struct MapScreenLocationLabelPoint {
    f32 x;
    f32 y;
} MapScreenLocationLabelPoint;

typedef struct MapScreenLocationLabelQuad {
    u8 bytes[0x30];
} MapScreenLocationLabelQuad;

typedef struct MapScreenLocationLabelMap {
    u8 pad_000[0x334];
    MapScreenLocationLabelPoint points_334[29];
    MapScreenLocationLabelQuad box_41C;
    MapScreenLocationLabelQuad line_44C;
    u8 pad_47C[0x8B4];
    f32 box_alpha_D30;
    u8 pad_D34[0x4C];
    f32 text_alpha_D80;
} MapScreenLocationLabelMap;

extern MapScreenLocationLabelMap *worldmap_screen_state;

extern u32 fn_8025A1A4(f32 value);
extern void sprite_fill_box(MapScreenLocationLabelQuad *quad, u32 colour, f32 depth, f32 x, f32 y, f32 width, f32 height);
extern void sprite_fill_line(MapScreenLocationLabelQuad *quad, u32 colour, f32 depth, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2);
extern void sprite_draw_flat_shape(MapScreenLocationLabelQuad *quad);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_depth(f32 depth);
extern void text_style_set_colour(s32 colour);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_colour_stack_pop(s32 amount);

void map_screen_location_label(s32 index)
{
    MapScreenLocationLabelLabel labels[29] = {
        { 6, "Pirate Isle" },
        { 7, "Shrine Island" },
        { 8, "Sailors' Island" },
        { 7, "Grand Fortress" },
        { 7, "Valuan Capital" },
        { 6, "Maw of Tartas" },
        { 6, "Maw of Tartas" },
        { 4, "Maramba" },
        { 8, "Temple of Pyrynn" },
        { 3, "Nasrad" },
        { 5, "Esparanza" },
        { 4, "Horteka" },
        { 3, "Rixis" },
        { 8, "Moon Stone Mtn." },
        { 7, "King's Hideout" },
        { 4, "Yafutoma" },
        { 6, "Mount Kazai" },
        { 8, "Ryu-kan's Island" },
        { 7, "Tenkou Island" },
        { 8, "Daccat's Island" },
        { 7, "Crescent Isle" },
        { 6, "Ruins of Ice" },
        { 7, "Gordo's Bistro" },
        { 7, "The Dark Rift" },
        { 7, "Dangral Island" },
        { 8, "Ilchymis' Island" },
        { 6, "Valuan Ruins" },
        { 5, "The Vortex" },
        { 8, "Hamachou Island" },
    };
    MapScreenLocationLabelMap *map;
    s16 text_x;
    s16 text_y;
    s16 left;
    s16 width;
    u32 colour;
    s16 x;
    s16 y;
    u16 right;
    f32 depth;
    f32 saved_depth;

    if (index < 29) {
        map = worldmap_screen_state;
        depth = -500.0f;
        colour = (fn_8025A1A4(255.0f * map->box_alpha_D30) << 24) | 0xFFFFFF;
        right = 0;
        if (map->points_334[index].x > 256.0f) {
            right = 1;
            x = (s16)((map->points_334[index].x - 128.0f) - 48.0f);
        } else {
            x = (s16)(48.0f + map->points_334[index].x);
        }
        if (map->points_334[index].y > 128.0f) {
            y = (s16)((map->points_334[index].y - 28.0f) - 32.0f);
        } else {
            y = (s16)(32.0f + map->points_334[index].y);
        }
        if (labels[index].cells > 5) {
            if (right == 1) {
                left = x - (labels[index].cells - 5) * 24;
            } else {
                left = x;
            }
            text_x = left + 2;
            width = 128 + (labels[index].cells - 5) * 24;
        } else {
            left = x;
            width = 128;
            text_x = x + (5 - labels[index].cells) * 12 + 2;
        }
        text_y = y + 2;
        sprite_fill_box(&map->box_41C, colour, depth, (f32)left, (f32)y, (f32)width, 28.0f);
        depth += 0.5f;
        if (right) {
            sprite_fill_line(&worldmap_screen_state->line_44C, colour, depth, 4.0f + worldmap_screen_state->points_334[index].x, worldmap_screen_state->points_334[index].y, (f32)(left + width), (f32)y, (f32)(left + width), (f32)(y + 28));
        } else {
            sprite_fill_line(&worldmap_screen_state->line_44C, colour, depth, 4.0f + worldmap_screen_state->points_334[index].x, worldmap_screen_state->points_334[index].y, (f32)left, (f32)y, (f32)left, (f32)(y + 28));
        }
        depth += 10.0f;
        sprite_draw_flat_shape(&worldmap_screen_state->box_41C);
        sprite_draw_flat_shape(&worldmap_screen_state->line_44C);
        colour = (fn_8025A1A4(255.0f * worldmap_screen_state->text_alpha_D80) << 24) | 0x100800;
        saved_depth = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_depth(depth);
        text_style_set_colour(colour);
        text_queue_at_position(text_x, text_y, labels[index].text);
        text_colour_stack_pop(1);
        text_style_set_depth(saved_depth);
    }
}
