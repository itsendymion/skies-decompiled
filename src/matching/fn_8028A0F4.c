typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct PrimitiveDrawColouredStrip2dVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} PrimitiveDrawColouredStrip2dVertex;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern f32 depth_2d_scale;
extern f32 depth_2d_offset;

extern void fn_8024E478(u8 primitive, u8 format, u16 count);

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

/* Emits `count` coloured vertices as a GX triangle strip (0x98) through vertex
   format 0. Depth is remapped with the global scale/offset pair and each
   colour word is rotated left by 8 bits before it is written. */
void primitive_draw_coloured_strip_2d(PrimitiveDrawColouredStrip2dVertex *vertex, int count)
{
    int index;

    fn_8024E478(0x98, 0, count);
    for (index = 0; index < count; index++) {
        GXPosition3f32(vertex->x, vertex->y, vertex->z * depth_2d_scale + depth_2d_offset);
        GXColor1u32(__rlwinm(vertex->color, 8, 0, 31));
        vertex++;
    }
}
