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

typedef struct StripsIndexedNormalColourStreamUv28Vertex {
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
    u32 colour;
} StripsIndexedNormalColourStreamUv28Vertex;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

static inline void GXNormal1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

static inline void GXColor1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

static inline void GXTexCoord1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position_normal_colour_uv(u32 first, u32 second, u32 third, u32 fourth);
extern void fn_8024D294(u32 vtxfmt, u32 attr, int cnt, u32 type, u8 frac);
extern void fn_8024DA00(s32, const void *, u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8, u8, u16);

/* Indexed position/normal/colour strips over 28-byte vertex records; the
 * texture coordinates are 16-bit pairs embedded after each vertex index. */
void strips_indexed_normal_colour_stream_uv_28(f32 type, s16 *stream, StripsIndexedNormalColourStreamUv28Vertex *vertices, s32 header, s32 mode)
{
    s32 extra;
    s32 count;
    u32 total;
    u8 format;
    u32 cull;
    u16 texcoord;
    s16 index;

    cull = (u32)-1;
    vertex_desc_set_position_normal_colour_uv(3, 3, 3, 3);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    if (type == 65.0f) {
        format = 2;
        fn_8024D294(2, 9, 1, 4, 0);
        fn_8024D294(2, 10, 0, 4, 0);
        fn_8024D294(2, 11, 1, 5, 0);
        fn_8024D294(2, 13, 1, 3, 8);
    } else {
        format = 3;
        fn_8024D294(3, 9, 1, 4, 0);
        fn_8024D294(3, 10, 0, 4, 0);
        fn_8024D294(3, 11, 1, 5, 0);
        fn_8024D294(3, 13, 1, 3, 10);
    }
    fn_8024DA00(9, &vertices->x, sizeof(StripsIndexedNormalColourStreamUv28Vertex));
    fn_8024DA00(10, &vertices->nx, sizeof(StripsIndexedNormalColourStreamUv28Vertex));
    fn_8024DA00(11, &vertices->colour, sizeof(StripsIndexedNormalColourStreamUv28Vertex));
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
            index = *stream++;
            stream += extra + 2;
            GXPosition1x16(index);
            GXNormal1x16(index);
            GXColor1x16(index);
            GXTexCoord1x16(texcoord++);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
