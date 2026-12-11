typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawQuadQuad {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 texture;
    u8 pad_0A[6];
    u8 color0[4];
    u8 color1[4];
    u8 color2[4];
    u8 color3[4];
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 u3;
    s16 v3;
    void *resource;
} BattleDrawQuadQuad;

typedef struct BattleDrawQuadTexturedVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} BattleDrawQuadTexturedVertex;

typedef struct BattleDrawQuadVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleDrawQuadVertex;

typedef struct BattleDrawQuadGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
} BattleDrawQuadGlobals;

extern BattleDrawQuadGlobals battle_state;
extern s32 render_submit_flags;

extern void effect_draw_depth_textured_strip(void *resource, s16 texture, BattleDrawQuadTexturedVertex *vertices, s32 count, s32 mode, s32 flags);
extern void effect_draw_depth_coloured_strip(BattleDrawQuadVertex *vertices, s32 count, s32 mode, s32 flags);

#define PACK_COLOR(c) (((u32)(c)[0] << 24) | ((u32)(c)[1] << 16) | ((u32)(c)[2] << 8) | (c)[3])

/* Same-TU copy of the retail accessor battle_render_get_submit_flags. */
static inline s32 get_draw_flags(void)
{
    return render_submit_flags;
}

void battle_draw_quad(BattleDrawQuadQuad *quad)
{
    f32 depth;

    if (battle_state.flags_6C & 0x20000) {
        depth = 100.0f;
    } else {
        depth = 99.98f;
    }
    if (quad->resource != 0) {
        BattleDrawQuadTexturedVertex vertices[4];

        vertices[0].x = (f32)quad->x0;
        vertices[0].y = (f32)quad->y0;
        vertices[0].u = (1.0f / 255.0f) * (f32)quad->u0;
        vertices[0].v = (1.0f / 255.0f) * (f32)quad->v0;
        vertices[1].x = vertices[0].x;
        vertices[1].y = (f32)quad->y1;
        vertices[1].u = (1.0f / 255.0f) * (f32)quad->u3;
        vertices[1].v = (1.0f / 255.0f) * (f32)quad->v3;
        vertices[2].x = (f32)quad->x1;
        vertices[2].y = vertices[0].y;
        vertices[2].u = (1.0f / 255.0f) * (f32)quad->u1;
        vertices[2].v = (1.0f / 255.0f) * (f32)quad->v1;
        vertices[3].x = vertices[2].x;
        vertices[3].y = vertices[1].y;
        vertices[3].u = (1.0f / 255.0f) * (f32)quad->u2;
        vertices[3].v = (1.0f / 255.0f) * (f32)quad->v2;
        vertices[0].z = depth;
        vertices[0].color = PACK_COLOR(quad->color0);
        vertices[1].z = depth;
        vertices[1].color = PACK_COLOR(quad->color1);
        vertices[2].z = depth;
        vertices[2].color = PACK_COLOR(quad->color2);
        vertices[3].z = depth;
        vertices[3].color = PACK_COLOR(quad->color3);
        effect_draw_depth_textured_strip(quad->resource, quad->texture, vertices, 4, 1, get_draw_flags());
    } else {
        BattleDrawQuadVertex vertices[4];

        vertices[0].x = (f32)quad->x0;
        vertices[0].y = (f32)quad->y0;
        vertices[1].x = vertices[0].x;
        vertices[1].y = (f32)quad->y1;
        vertices[2].x = (f32)quad->x1;
        vertices[2].y = vertices[0].y;
        vertices[3].x = vertices[2].x;
        vertices[3].y = vertices[1].y;
        vertices[0].z = depth;
        vertices[0].color = PACK_COLOR(quad->color0);
        vertices[1].z = depth;
        vertices[1].color = PACK_COLOR(quad->color1);
        vertices[2].z = depth;
        vertices[2].color = PACK_COLOR(quad->color2);
        vertices[3].z = depth;
        vertices[3].color = PACK_COLOR(quad->color3);
        effect_draw_depth_coloured_strip(vertices, 4, 1, get_draw_flags());
    }
}
