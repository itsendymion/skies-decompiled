typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    s16 s16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct LitVertex {
    f32 x, y, z;
    f32 nx, ny, nz;
    u32 texcoords;
} LitVertex;

extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;
extern void fn_8024D25C(void);
extern void fn_8024CD94(u32 attr, s32 type);
extern void fn_8024D294(u32 vtxfmt, u32 attr, int cnt, u32 type, u8 frac);
extern void fn_8024E6DC(s32 mode);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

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

static inline void GXTexCoord2u16(u16 s, u16 t)
{
    GXWGFifo.u16 = s;
    GXWGFifo.u16 = t;
}

/* Direct-mode strips of 28-byte vertices (position, normal and two
 * byte-packed texture coordinates); nonzero counts required. */
void strips_direct_normal_packed_uv_28_skipping(s16 *stream, LitVertex *vertices, s32 header, s32 mode)
{
    s32 extra;
    s32 count;
    u32 total;
    u32 cull;
    LitVertex *vertex;

    cull = (u32)-1;
    fn_8024D25C();
    fn_8024CD94(9, 1);
    fn_8024CD94(10, 1);
    fn_8024CD94(13, 1);
    fn_8024CD94(14, 1);
    fn_8024D294(4, 9, 1, 4, 0);
    fn_8024D294(4, 10, 0, 4, 0);
    fn_8024D294(4, 13, 1, 3, 8);
    fn_8024D294(4, 14, 1, 3, 8);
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
        fn_8024E478(0x98, 4, count);
        do {
            vertex = &vertices[*stream++];
            stream += extra + 2;
            {
                f32 x = vertex->x;
                f32 y = vertex->y;
                f32 z = vertex->z;
                f32 nx = vertex->nx;
                f32 ny = vertex->ny;
                f32 nz = vertex->nz;
                u32 texcoords = vertex->texcoords;
                GXPosition3f32(x, y, z);
                GXNormal3f32(nx, ny, nz);
                GXTexCoord2u16((texcoords >> 8) & 0xFF, (texcoords >> 16) & 0xFF);
                GXTexCoord2u16(texcoords >> 24, texcoords & 0xFF);
            }
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
