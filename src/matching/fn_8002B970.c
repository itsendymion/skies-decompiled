typedef unsigned int u32;

extern float status_quad_vertices[24];

extern int colour_is_translucent(u32 value);
extern void primitive_textured_strip_2d(float *vertices, int count, int mode);

void battle_draw_textured_quad(float *arg0, float *arg1, u32 color, float depth) {
    int mode;

    mode = colour_is_translucent(color);

    status_quad_vertices[0] = arg0[2];
    status_quad_vertices[1] = arg0[0];
    status_quad_vertices[2] = depth;
    *(u32 *)&status_quad_vertices[5] = color;

    status_quad_vertices[6] = arg0[2];
    status_quad_vertices[7] = arg0[1];
    status_quad_vertices[8] = depth;
    *(u32 *)&status_quad_vertices[11] = color;

    status_quad_vertices[12] = arg0[3];
    status_quad_vertices[13] = arg0[0];
    status_quad_vertices[14] = depth;
    *(u32 *)&status_quad_vertices[17] = color;

    status_quad_vertices[18] = arg0[3];
    status_quad_vertices[19] = arg0[1];

    status_quad_vertices[2] = depth;
    status_quad_vertices[3] = arg1[0];
    status_quad_vertices[4] = arg1[1];
    *(u32 *)&status_quad_vertices[5] = color;

    status_quad_vertices[8] = depth;
    status_quad_vertices[9] = arg1[2];
    status_quad_vertices[10] = arg1[3];
    *(u32 *)&status_quad_vertices[11] = color;

    status_quad_vertices[14] = depth;
    status_quad_vertices[15] = arg1[4];
    status_quad_vertices[16] = arg1[5];
    *(u32 *)&status_quad_vertices[17] = color;

    status_quad_vertices[20] = depth;
    status_quad_vertices[21] = arg1[6];
    status_quad_vertices[22] = arg1[7];
    *(u32 *)&status_quad_vertices[23] = color;

    primitive_textured_strip_2d(status_quad_vertices, 4, mode);
}
