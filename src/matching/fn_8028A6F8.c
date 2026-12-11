typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct PrimitiveDrawTexturedStrip3dVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} PrimitiveDrawTexturedStrip3dVertex;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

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

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

/* Emits `count` textured, coloured vertices as a GX triangle strip (0x98)
   through vertex format 0: position, colour rotated left by 8 bits, then
   the texture coordinate. */
void primitive_draw_textured_strip_3d(PrimitiveDrawTexturedStrip3dVertex *vertex, int count)
{
    int index;

    fn_8024E478(0x98, 0, count);
    for (index = 0; index < count; index++) {
        GXPosition3f32(vertex->x, vertex->y, vertex->z);
        GXColor1u32(__rlwinm(vertex->color, 8, 0, 31));
        GXTexCoord2f32(vertex->s, vertex->t);
        vertex++;
    }
}
