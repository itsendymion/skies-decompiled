typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MarkerSource {
    u32 texture;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} MarkerSource;

typedef struct MarkerModel {
    u32 source_index;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u32 material;
} MarkerModel;

typedef struct MarkerRecord {
    void* sources;
    MarkerModel* model;
    s32 frame_count;
    f32 field_0C;
    f32 field_10;
    f32 x;
    f32 y;
} MarkerRecord;

typedef struct MarkerQuad {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} MarkerQuad;

extern f32 lbl_8034BE10;
extern f32 lbl_8034BE18;
extern f32 lbl_8034BE28;

extern s32 sprite_group_can_draw(MarkerRecord* record);
extern f32 screen_depth_map_range(f32 value);
extern void packed_colour_scale_bytes(u32 color, u8* out, f32 scale_rgb, f32 scale_alpha);
extern void sprite_rect_set_colour(u32 value);
extern void sprite_rect_bind_texture_and_colour(u32 texture, u32 material);
extern void sprite_rect_draw(f32 depth, MarkerQuad* quad);

void sprite_group_draw_marker(MarkerRecord* record, f32 z, f32 scale_rgb, f32 scale_alpha) {
    u8 color_bytes[4];
    MarkerQuad quad;
    f32 depth;
    u32 old_material;
    MarkerSource* source;
    MarkerModel* model;
    u32 color;

    if (sprite_group_can_draw(record) == 0) {
        return;
    }

    if (z > lbl_8034BE28) {
        z = lbl_8034BE28;
    }
    if (scale_rgb < lbl_8034BE10) {
        scale_rgb = lbl_8034BE10;
    }
    if (scale_alpha < lbl_8034BE10) {
        scale_alpha = lbl_8034BE10;
    }
    if (lbl_8034BE18 < scale_alpha) {
        scale_alpha = lbl_8034BE18;
    }

    depth = screen_depth_map_range(z);
    model = record->model;
    old_material = model->material;
    source = (MarkerSource*)record->sources + model->source_index;

    packed_colour_scale_bytes(old_material, color_bytes, scale_rgb, scale_alpha);
    color = ((u32)color_bytes[0] << 24) +
            ((u32)color_bytes[1] << 16) +
            ((u32)color_bytes[2] << 8) +
            color_bytes[3];
    model->material = color;

    quad.x0 = record->x + model->x0;
    quad.y0 = record->y + model->y0;
    quad.x1 = record->x + model->x1;
    quad.y1 = record->y + model->y1;
    quad.u0 = source->u0;
    quad.v0 = source->v0;
    quad.u1 = source->u1;
    quad.v1 = source->v1;

    sprite_rect_set_colour(model->material);
    sprite_rect_bind_texture_and_colour(source->texture, model->material);
    sprite_rect_draw(depth, &quad);
    model->material = old_material;
}
