typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct SpriteRect {
    f32 x0, y0;
    f32 x1, y1;
    f32 u0, v0;
    f32 u1, v1;
} SpriteRect;

extern s32 sprite_rect_one_colour;
extern u32 sprite_rect_second_colour;
extern u32 sprite_rect_colour;
extern void *sprite_rect_blend;
extern f32 depth_2d_scale;
extern f32 depth_2d_offset;

extern void primitive_apply_pipeline_preset(s32 mode, void *texture);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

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

void sprite_rect_draw(SpriteRect *rect, f32 z)
{
    f32 u0, v0, u1, v1;
    f32 x0, y0, x1, y1;
    u32 color;
    u32 second;

    z = z * depth_2d_scale + depth_2d_offset;
    x0 = rect->x0;
    y0 = rect->y0;
    x1 = rect->x1;
    y1 = rect->y1;
    u0 = rect->u0;
    v0 = rect->v0;
    u1 = rect->u1;
    v1 = rect->v1;
    if (sprite_rect_one_colour == 1) {
        primitive_apply_pipeline_preset(0, sprite_rect_blend);
        fn_8024E478(0x80, 0, 4);
        GXPosition3f32(x0, y0, z);
        color = sprite_rect_colour;
        GXColor1u32(color);
        GXTexCoord2f32(u0, v0);
        GXPosition3f32(x0, y1, z);
        GXColor1u32(color);
        GXTexCoord2f32(u0, v1);
        GXPosition3f32(x1, y1, z);
        GXColor1u32(color);
        GXTexCoord2f32(u1, v1);
        GXPosition3f32(x1, y0, z);
        GXColor1u32(color);
        GXTexCoord2f32(u1, v0);
    } else {
        primitive_apply_pipeline_preset(1, sprite_rect_blend);
        fn_8024E478(0x80, 0, 4);
        GXPosition3f32(x0, y0, z);
        color = sprite_rect_colour;
        GXColor1u32(color);
        second = sprite_rect_second_colour;
        GXColor1u32(second);
        GXTexCoord2f32(u0, v0);
        GXPosition3f32(x0, y1, z);
        GXColor1u32(color);
        GXColor1u32(second);
        GXTexCoord2f32(u0, v1);
        GXPosition3f32(x1, y1, z);
        GXColor1u32(color);
        GXColor1u32(second);
        GXTexCoord2f32(u1, v1);
        GXPosition3f32(x1, y0, z);
        GXColor1u32(color);
        GXColor1u32(second);
        GXTexCoord2f32(u1, v0);
    }
}
