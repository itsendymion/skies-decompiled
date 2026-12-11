typedef unsigned int u32;
typedef float f32;

typedef struct BootSetDepthStateAndQuadVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BootSetDepthStateAndQuadVertex;

extern f32 projection_state[];
extern BootSetDepthStateAndQuadVertex coloured_strip_vertices[4];
extern const f32 lbl_8034BEA8;

extern void fn_80251AAC(int update_enable);
extern void fn_80251AD8(int update_enable);
extern void fn_80251B04(int compare_enable, int function, int update_enable);
extern void primitive_coloured_strip_2d(void *vertices, int count, int mode);

void boot_set_depth_state_and_quad(void) {
    f32 fill;

    fn_80251AAC(0);
    fn_80251AD8(0);
    fn_80251B04(1, 7, 1);

    fill = lbl_8034BEA8;
    coloured_strip_vertices[0].y = fill;
    coloured_strip_vertices[0].x = fill;
    coloured_strip_vertices[0].z = fill;
    coloured_strip_vertices[0].color = (u32)-1;
    coloured_strip_vertices[1].x = fill;
    coloured_strip_vertices[1].y = projection_state[11];
    coloured_strip_vertices[1].z = fill;
    coloured_strip_vertices[1].color = (u32)-1;
    coloured_strip_vertices[2].x = projection_state[10];
    coloured_strip_vertices[2].y = fill;
    coloured_strip_vertices[2].z = fill;
    coloured_strip_vertices[2].color = (u32)-1;
    coloured_strip_vertices[3].x = projection_state[10];
    coloured_strip_vertices[3].y = projection_state[11];
    coloured_strip_vertices[3].z = fill;
    coloured_strip_vertices[3].color = (u32)-1;

    primitive_coloured_strip_2d(&coloured_strip_vertices, 4, 0);
    fn_80251B04(1, 3, 1);
    fn_80251AAC(1);
    fn_80251AD8(1);
}
