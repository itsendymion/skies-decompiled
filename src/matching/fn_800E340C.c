typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MinimapLayerDrawTypeData {
    s32 type;
    char pad_04[0x28];
    u32 value_2C;
    u32 value_30;
} MinimapLayerDrawTypeData;

typedef struct MinimapLayerDrawContainer {
    char pad_00[0x10];
    MinimapLayerDrawTypeData *type_data;
    char pad_14[0x0C];
    void *resource;
} MinimapLayerDrawContainer;

typedef struct MinimapLayerDrawState {
    char pad_00[0x1C8];
    MinimapLayerDrawContainer *container;
} MinimapLayerDrawState;

extern void route_object_push_draw_context(void *state);
extern s32 render_texture_select_list(void *resource);
extern void sprite_rect_begin(s32 value);
extern void sprite_rect_bind_texture_and_colour(s32 value, u32 sentinel);
extern f32 screen_depth_map_range(f32 value);
extern void sprite_rect_draw(f32 *values, f32 depth);
extern void sprite_rect_empty_stub(void);
extern s32 draw_context_pop(void *destination);

void minimap_layer_draw(MinimapLayerDrawState *state, f32 depth, s32 value) {
    f32 values[8];
    u32 x;
    u32 y;

    route_object_push_draw_context(state);
    render_texture_select_list(state->container->resource);
    sprite_rect_begin(1);
    sprite_rect_bind_texture_and_colour(value, -1);

    if (state->container->type_data->type > 10) {
        x = state->container->type_data->value_2C;
    } else {
        x = 0;
    }
    values[0] = (f32)x;

    if (state->container->type_data->type > 11) {
        y = state->container->type_data->value_30;
    } else {
        y = 0;
    }
    values[1] = (f32)y;

    values[2] = 128.0f + values[0];
    values[3] = 128.0f + values[1];
    values[4] = 0.0f;
    values[5] = 0.0f;
    values[6] = 1.0f;
    values[7] = 1.0f;

    sprite_rect_draw(values, screen_depth_map_range(-1.08f + depth));
    sprite_rect_empty_stub();
    draw_context_pop(0);
}
