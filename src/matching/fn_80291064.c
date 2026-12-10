typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(u32 color)
{
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

typedef struct TexturedVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} TexturedVertex;

extern f32 depth_2d_scale;
extern f32 depth_2d_offset;

extern void view_load_screen_projection(void);
extern void primitive_apply_pipeline_preset(s32 preset, s32 enabled);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

/* Select render preset 0, then submit `count` coloured, textured vertices as
 * a triangle strip with z mapped through the current depth scale and offset. */
void primitive_textured_strip_2d(const TexturedVertex *vertices, s32 count, s32 enabled)
{
    s32 i;

    view_load_screen_projection();
    primitive_apply_pipeline_preset(0, enabled);
    fn_8024E478(0x98, 0, count);
    for (i = 0; i < count; i++) {
        GXPosition3f32(vertices->x, vertices->y, vertices->z * depth_2d_scale + depth_2d_offset);
        GXColor1u32(__rlwinm(vertices->color, 8, 0, 31));
        GXTexCoord2f32(vertices->s, vertices->t);
        vertices++;
    }
}
