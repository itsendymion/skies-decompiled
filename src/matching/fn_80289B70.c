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

extern f32 depth_2d_scale;
extern f32 depth_2d_offset;

extern void view_load_screen_projection(void);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

/* Line list from packed (x, y) pairs; every vertex takes the same depth,
 * mapped through the current depth scale and offset. */
void primitive_draw_lines_2d(const f32 *points, s32 count, f32 depth)
{
    s32 lines;
    s32 i;

    lines = count >> 1;
    view_load_screen_projection();
    fn_8024E478(0xA8, 0, count);
    depth = depth * depth_2d_scale + depth_2d_offset;
    for (i = 0; i < lines; i++) {
        GXPosition3f32(points[0], points[1], depth);
        GXPosition3f32(points[2], points[3], depth);
        points += 4;
    }
}
