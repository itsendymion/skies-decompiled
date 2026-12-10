typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union {
    u8 u8;
    u16 u16;
    s16 s16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

typedef struct PosNrmColorVertex {
    f32 x, y, z;
    f32 nx, ny, nz;
    u32 color;
} PosNrmColorVertex;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXNormal3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(u32 color)
{
    GXWGFifo.u32 = color;
}

extern void vertex_desc_set_position_normal_colour(u32 first, u32 second, u32 third);
extern void fn_8024D294(s32 format, s32 attribute, s32 count, s32 type, u8 fraction);
extern void fn_8024E6DC(s32 mode);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;

/* Direct position+normal+colour strips over 28-byte records.
 * `header` packs the strip count (low 14 bits) and the number of extra
 * halfwords after each vertex index (bits 14-15); a negative strip length
 * (reversed winding) takes its cull mode from the first table. */
void strips_direct_normal_colour_28_second(s16 *stream, const PosNrmColorVertex *vertices, s32 header, s32 mode)
{
    s32 count;
    u32 total;
    u32 cull;
    s32 extra;
    const PosNrmColorVertex *v;

    cull = (u32)-1;
    vertex_desc_set_position_normal_colour(1, 1, 1);
    fn_8024D294(0, 9, 1, 4, 0);
    fn_8024D294(0, 10, 0, 4, 0);
    fn_8024D294(0, 11, 1, 5, 0);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    do {
        count = *stream++;
        if (count < 0) {
            count = -count;
            if (cull != strip_cull_modes_reversed[mode][chunk_draw_layer]) {
                cull = strip_cull_modes_reversed[mode][chunk_draw_layer];
                fn_8024E6DC(cull);
            }
        } else {
            if (cull != strip_cull_modes[mode][chunk_draw_layer]) {
                cull = strip_cull_modes[mode][chunk_draw_layer];
                fn_8024E6DC(cull);
            }
        }
        total += count;
        fn_8024E478(0x98, 0, count);
        do {
            v = &vertices[*stream++];
            stream += extra;
            {
                f32 x = v->x;
                f32 y = v->y;
                f32 z = v->z;
                f32 nx = v->nx;
                f32 ny = v->ny;
                f32 nz = v->nz;
                u32 color = v->color;
                GXPosition3f32(x, y, z);
                GXNormal3f32(nx, ny, nz);
                GXColor1u32(color);
            }
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
