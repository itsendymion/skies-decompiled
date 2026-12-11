typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

typedef struct SpriteDrawFlatShapeVertex {
    f32 x;
    f32 y;
    f32 depth;
    u32 color;
} SpriteDrawFlatShapeVertex;

typedef struct SpriteDrawFlatShapeRecord {
    u32 kind;
    f32 depth;
    void *target;
    u32 color;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
} SpriteDrawFlatShapeRecord;

extern f32 screen_depth_map_range(f32 value);
extern void primitive_begin_coloured_strip_2d(void *target);
extern void primitive_draw_coloured_strip_2d(SpriteDrawFlatShapeVertex *vertices, s32 count);
extern void primitive_end_coloured_strip_2d(void);

f32 sprite_draw_flat_shape(SpriteDrawFlatShapeRecord *record) {
    SpriteDrawFlatShapeVertex vertices[4];
    f32 depth;
    s32 count;

    depth = screen_depth_map_range(record->depth);
    if (record->kind == 3) {
        count = 3;
        vertices[0].x = record->field_10;
        vertices[0].y = record->field_20;
        vertices[0].depth = depth;
        vertices[0].color = record->color;
        vertices[1].x = record->field_14;
        vertices[1].y = record->field_24;
        vertices[1].depth = depth;
        vertices[1].color = record->color;
        vertices[2].x = record->field_18;
        vertices[2].y = record->field_28;
        vertices[2].depth = depth;
        vertices[2].color = record->color;
    } else {
        count = 4;
        vertices[0].x = record->field_10;
        vertices[0].y = record->field_20;
        vertices[0].depth = depth;
        vertices[0].color = record->color;
        vertices[1].x = record->field_1c;
        vertices[1].y = record->field_2c;
        vertices[1].depth = depth;
        vertices[1].color = record->color;
        vertices[2].x = record->field_14;
        vertices[2].y = record->field_24;
        vertices[2].depth = depth;
        vertices[2].color = record->color;
        vertices[3].x = record->field_18;
        vertices[3].y = record->field_28;
        vertices[3].depth = depth;
        vertices[3].color = record->color;
    }

    primitive_begin_coloured_strip_2d(record->target);
    primitive_draw_coloured_strip_2d(vertices, count);
    primitive_end_coloured_strip_2d();
    return record->depth;
}
