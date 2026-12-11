typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawFlatRectangleVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleDrawFlatRectangleVertex;

extern u32 render_submit_flags;

extern f32 screen_depth_map_range(f32 depth);
extern void effect_draw_depth_coloured_strip(BattleDrawFlatRectangleVertex *vertices, s32 count, s32 resource, u32 flags);

/* Draws a flat-coloured rectangle scaled from integer screen bounds. */
void battle_draw_flat_rectangle(s16 left, s16 top, s16 right, s16 bottom, u32 color, f32 scale, f32 depth)
{
    BattleDrawFlatRectangleVertex vertices[4];
    f32 z;
    f32 x0;
    f32 y0;
    f32 y1;

    z = screen_depth_map_range(depth);
    x0 = vertices[0].x = (f32)left * scale;
    y0 = vertices[0].y = (f32)top * scale;
    vertices[1].x = x0;
    y1 = vertices[1].y = (f32)bottom * scale;
    vertices[2].x = (f32)right * scale;
    vertices[2].y = y0;
    /* Retail reads the first vertex's y here, not the right edge. */
    vertices[3].x = vertices[0].y;
    vertices[3].y = y1;
    vertices[0].z = z;
    vertices[0].color = color;
    vertices[1].z = z;
    vertices[1].color = color;
    vertices[2].z = z;
    vertices[2].color = color;
    vertices[3].z = z;
    vertices[3].color = color;
    effect_draw_depth_coloured_strip(vertices, 4, 1, render_submit_flags & ~0x4000);
}
