typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_8034BC30;
extern const f32 lbl_8034BC34;

extern void render_texture_select_list(void *resource);
extern void sprite_rect_begin(int value);
extern void sprite_rect_bind_texture_and_colour(int value, u32 flags);
extern void sprite_rect_draw(f32 *values, f32 depth);
extern void sprite_rect_empty_stub(void);

typedef struct EndingDrawRectQuadRect {
    u32 value;
    f32 coords[8];
} EndingDrawRectQuadRect;

void ending_draw_rect_quad(void *resource, f32 x_offset, f32 y_offset,
                 f32 depth, EndingDrawRectQuadRect *rect, u32 flags) {
    f32 values[8];

    if (y_offset < lbl_8034BC34) {
        return;
    }
    if (y_offset > lbl_8034BC30) {
        return;
    }

    render_texture_select_list(resource);

    values[0] = rect->coords[0] + x_offset;
    values[1] = rect->coords[1] + y_offset;
    values[2] = rect->coords[2] + x_offset;
    values[3] = rect->coords[3] + y_offset;
    values[4] = rect->coords[4];
    values[5] = rect->coords[5];
    values[6] = rect->coords[6];
    values[7] = rect->coords[7];

    sprite_rect_begin(1);
    sprite_rect_bind_texture_and_colour(rect->value, flags);
    sprite_rect_draw(values, depth);
    sprite_rect_empty_stub();
}
