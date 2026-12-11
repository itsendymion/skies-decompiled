typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct StripsDirectNormalStreamUv28Vertex {
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
    u32 word18; /* not submitted by this emitter */
} StripsDirectNormalStreamUv28Vertex;

typedef union {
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

static inline void GXNormal3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;
extern void vertex_desc_set_position_normal_uv(u32 first, u32 second, u32 third);
extern void fn_8024D294(u32 vtxfmt, u32 attr, int cnt, u32 type, u8 frac);
extern void fn_8024DA00(s32 attr, const void *base, u8 stride);
extern void fn_8024E6DC(s32 mode);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

void strips_direct_normal_stream_uv_28(f32 type, s16 *stream, StripsDirectNormalStreamUv28Vertex *vertices, s32 header, s32 mode)
{
    s32 extra;
    s32 count;
    u32 total;
    u8 format;
    u32 cull;
    StripsDirectNormalStreamUv28Vertex *v;
    s32 index;

    cull = (u32)-1;
    vertex_desc_set_position_normal_uv(1, 1, 3);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    if (type == 65.0f) {
        format = 2;
        fn_8024D294(2, 9, 1, 4, 0);
        fn_8024D294(2, 10, 0, 4, 0);
        fn_8024D294(2, 13, 1, 3, 8);
    } else {
        format = 3;
        fn_8024D294(3, 9, 1, 4, 0);
        fn_8024D294(3, 10, 0, 4, 0);
        fn_8024D294(3, 13, 1, 3, 10);
    }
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
        fn_8024DA00(13, stream + 1, 6);
        fn_8024E478(0x98, format, count);
        index = 0;
        do {
            v = &vertices[*stream++];
            stream += extra + 2;
            {
                f32 x = v->x;
                f32 y = v->y;
                f32 z = v->z;
                f32 nx = v->nx;
                f32 ny = v->ny;
                f32 nz = v->nz;
                GXPosition3f32(x, y, z);
                GXNormal3f32(nx, ny, nz);
            }
            GXTexCoord1x16(index);
            index++;
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
