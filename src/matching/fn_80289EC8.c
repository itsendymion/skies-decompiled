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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern void view_load_projection(void);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

/* Emit `count` points as `count / 2` independent line segments. */
void primitive_draw_lines_3d(const Vec3 *points, s32 count)
{
    s32 lines;
    s32 i;

    lines = count >> 1;
    view_load_projection();
    fn_8024E478(0xA8, 0, count);
    for (i = 0; i < lines; i++) {
        GXPosition3f32(points[0].x, points[0].y, points[0].z);
        GXPosition3f32(points[1].x, points[1].y, points[1].z);
        points += 2;
    }
}
