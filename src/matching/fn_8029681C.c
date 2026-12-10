typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern void fn_8024E638(u8 pointSize, u32 texOffset);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

/* Draws `count` (nonzero) points as single-vertex GX_POINTS primitives. */
void primitive_draw_points(const Vec3 *points, s32 count, f32 size)
{
    fn_8024E638(12.0f * size, 0);
    do {
        fn_8024E478(0xB8, 0, 1);
        GXPosition3f32(points->x, points->y, points->z);
        points++;
    } while (--count != 0);
}
