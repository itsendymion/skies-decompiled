typedef float f32;
typedef unsigned int u32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} BattleDrawTexturedPacketAtDepthVertex;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;
    u32 field20;
    u32 field24;
    u32 color0;
    u32 color1;
    u32 color2;
    u32 color3;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 u2;
    f32 v2;
    f32 u3;
    f32 v3;
} BattleDrawTexturedPacketAtDepthSource;

extern char default_texture_list;
extern void render_texture_select_list(void *resource);
extern void render_texture_bind_by_key(void *arg0);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(BattleDrawTexturedPacketAtDepthVertex *vertices, int count, int mode);

void battle_draw_textured_packet_at_depth(BattleDrawTexturedPacketAtDepthSource *source, f32 depth) {
    BattleDrawTexturedPacketAtDepthVertex vertices[4];

    render_texture_select_list(&default_texture_list);
    render_texture_bind_by_key((void *)0x1869E);
    depth = screen_depth_map_range(depth);

    vertices[0].x = source->x0;
    vertices[0].y = source->y0;
    vertices[0].z = depth;
    vertices[0].u = source->u0;
    vertices[0].v = source->v0;
    vertices[0].color = source->color0;

    vertices[1].x = source->x1;
    vertices[1].y = source->y1;
    vertices[1].z = depth;
    vertices[1].u = source->u1;
    vertices[1].v = source->v1;
    vertices[1].color = source->color1;

    vertices[2].x = source->x2;
    vertices[2].y = source->y2;
    vertices[2].z = depth;
    vertices[2].u = source->u2;
    vertices[2].v = source->v2;
    vertices[2].color = source->color2;

    vertices[3].x = source->x3;
    vertices[3].y = source->y3;
    vertices[3].z = depth;
    vertices[3].u = source->u3;
    vertices[3].v = source->v3;
    vertices[3].color = source->color3;

    primitive_textured_strip_2d(vertices, 4, 1);
}
