typedef float f32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern u32 battle_axis_marker_colors[4];
extern const f32 lbl_803485BC;
extern const f32 lbl_803485B0;
extern void primitive_setup_lines(u32 color, int enabled, f32 intensity);
extern void primitive_draw_lines_3d(Vec3f *vertices, int count);
extern void primitive_end_lines_2d(void);

void battle_draw_axis_marker(Vec3f *center, int source_index, int radius) {
    enum { VertexCount = 9 };
    u32 colors[4];
    Vec3f vertices[VertexCount];
    f32 delta;

    colors[0] = battle_axis_marker_colors[0];
    colors[1] = battle_axis_marker_colors[1];
    colors[2] = battle_axis_marker_colors[2];
    colors[3] = battle_axis_marker_colors[3];

    if ((u8)source_index >= 4) {
        source_index = 1;
    }

    delta = lbl_803485BC * (f32)(u8)radius;

    vertices[0].x = center->x + delta;
    vertices[0].y = center->y;
    vertices[0].z = center->z;
    vertices[1].x = center->x - delta;
    vertices[1].y = center->y;
    vertices[1].z = center->z;
    vertices[2].x = center->x;
    vertices[2].y = center->y + delta;
    vertices[2].z = center->z;
    vertices[3].x = center->x;
    vertices[3].y = center->y - delta;
    vertices[3].z = center->z;
    vertices[4].x = center->x;
    vertices[4].y = center->y;
    vertices[4].z = center->z + delta;
    vertices[5].x = center->x;
    vertices[5].y = center->y;
    vertices[5].z = center->z - delta;

    primitive_setup_lines(colors[(u8)source_index], 0, lbl_803485B0);
    primitive_draw_lines_3d(vertices, VertexCount);
    primitive_end_lines_2d();
}
