typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct BattleDrawScreenQuadAtDepthQuad {
    f32 xy[4][2];
    u8 pad_20[8];
    u8 color[4][4];
    f32 uv[4][2];
} BattleDrawScreenQuadAtDepthQuad;

typedef struct BattleDrawScreenQuadAtDepthColorVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleDrawScreenQuadAtDepthColorVertex;

typedef struct BattleDrawScreenQuadAtDepthTexVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} BattleDrawScreenQuadAtDepthTexVertex;

extern void viewport_unproject_point(f32 x, f32 y, f32 z, f32 *out);
extern void primitive_coloured_strip_2d(void *vertices, s32 count, s32 blend);
extern s32 render_texture_bind_by_key(u32 id);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void primitive_textured_strip_3d(void *vertices, s32 count, s32 blend);
extern void render_matrix_pop(void);

/* Draws a screen quad at depth: each corner is unprojected by viewport_unproject_point at
   z = -1 / depth (clamped to at most -1.1) and packed with its RGBA colour.
   Mode 2 draws untextured coloured vertices; any other mode draws textured
   vertices after binding texture id 99998. Blending is requested for mode 1
   or when any corner's first colour byte is below 0xFF. */
void battle_draw_screen_quad_at_depth(BattleDrawScreenQuadAtDepthQuad *quad, s8 mode, f32 depth)
{
    s32 blend = 0;
    f32 z;
    s32 i;
    BattleDrawScreenQuadAtDepthColorVertex *vertex;
    BattleDrawScreenQuadAtDepthTexVertex *tex;
    f32 point[3];
    BattleDrawScreenQuadAtDepthColorVertex plain[4];
    BattleDrawScreenQuadAtDepthTexVertex textured[4];

    z = -1.0f / depth;
    if (z > -1.1f) {
        z = -1.1f;
    }
    if (mode == 1) {
        blend = 1;
    }
    if (mode == 2) {
        vertex = plain;
        for (i = 0; i < 4; i++) {
            viewport_unproject_point(quad->xy[i][0], quad->xy[i][1], z, point);
            vertex->x = point[0];
            vertex->y = point[1];
            vertex->z = point[2];
            vertex->color = ((u32)quad->color[i][0] << 24) | (quad->color[i][1] << 16) |
                             (quad->color[i][2] << 8) | quad->color[i][3];
            if (quad->color[i][0] < 0xFF) {
                blend = 1;
            }
            vertex++;
        }
        primitive_coloured_strip_2d(plain, 4, blend);
    } else {
        tex = textured;
        for (i = 0; i < 4; i++) {
            viewport_unproject_point(quad->xy[i][0], quad->xy[i][1], z, point);
            tex->x = point[0];
            tex->y = point[1];
            tex->z = point[2];
            tex->u = quad->uv[i][0];
            tex->v = quad->uv[i][1];
            tex->color = ((u32)quad->color[i][0] << 24) | (quad->color[i][1] << 16) |
                                (quad->color[i][2] << 8) | quad->color[i][3];
            if (quad->color[i][0] < 0xFF) {
                blend = 1;
            }
            tex++;
        }
        render_texture_bind_by_key(99998);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        primitive_textured_strip_3d(textured, 4, blend);
        render_matrix_pop();
    }
}
