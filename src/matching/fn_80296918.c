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

extern void view_load_projection(void);
extern void view_load_projection_no_model(void);
extern void fn_8024E638(u8 pointSize, u32 texOffset);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);
extern void render_matrix_transform_point(const void *matrix, const void *input, void *output);

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

void primitive_draw_textured_points(const Vec3 *points, s32 count, f32 first_size, f32 size)
{
    Vec3 transformed;
    f32 left, right, top, bottom, z;

    if (first_size == size) {
        view_load_projection();
        fn_8024E638(12.0f * size, 5);
        do {
            fn_8024E478(0xB8, 0, 1);
            GXPosition3f32(points->x, points->y, points->z);
            points++;
            GXTexCoord2f32(0.0f, 0.0f);
        } while (--count != 0);
    } else {
        view_load_projection_no_model();
        do {
            render_matrix_transform_point(0, points, &transformed);
            left = transformed.x - size;
            right = transformed.x + size;
            top = transformed.y + size;
            bottom = transformed.y - size;
            z = transformed.z;
            points++;
            fn_8024E478(0x80, 0, 4);
            GXPosition3f32(left, top, z);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(left, bottom, z);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(right, bottom, z);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(right, top, z);
            GXTexCoord2f32(1.0f, 0.0f);
        } while (--count != 0);
    }
}
