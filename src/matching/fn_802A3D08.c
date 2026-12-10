typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct Vertex {
    f32 x, y, z;
    u32 color; /* not sent by this emitter */
} Vertex;

extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position_uv(u32 first, u32 second);
extern void fn_8024D294(s32, s32, s32, s32, u8);
extern void fn_8024DA00(s32, const void *, u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8, u8, u16);

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

/* Direct-position strips over 16-byte records (the colour word is not sent), each vertex followed in the
 * stream by an s16 texcoord pair that GX reads as indexed TEX0 data: the TEX0
 * array starts one halfword after each strip's count with a 6-byte stride, and
 * the running index 0, 1, 2... selects the pair. `scale` picks the texcoord
 * format: 65.0 uses vertex format 2 (8 fractional bits), anything else format 3
 * (10 fractional bits). `header` packs the strip count (low 14 bits) and the
 * number of extra halfwords after each entry (bits 14-15); a negative strip
 * length (reversed winding) takes its cull mode from the first table. */
void strips_direct_stream_uv_16(f32 scale, s16 *stream, const Vertex *vertices, s32 header, s32 mode)
{
    s32 count;
    u32 total;
    u8 format;
    u32 cull;
    s32 extra;
    const Vertex *v;
    u16 texcoord;

    cull = (u32)-1;
    vertex_desc_set_position_uv(1, 3);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    if (scale == 65.0f) {
        format = 2;
        fn_8024D294(2, 9, 1, 4, 0);
        fn_8024D294(2, 13, 1, 3, 8);
    } else {
        format = 3;
        fn_8024D294(3, 9, 1, 4, 0);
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
        texcoord = 0;
        do {
            v = &vertices[*stream++];
            stream += extra + 2;
            {
                f32 x = v->x;
                f32 y = v->y;
                f32 z = v->z;
                GXPosition3f32(x, y, z);
                GXTexCoord1x16(texcoord);
            }
            texcoord++;
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
