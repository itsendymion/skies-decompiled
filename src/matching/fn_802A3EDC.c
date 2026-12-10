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
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;
extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;
extern void vertex_desc_set_position_normal(u32 first, u32 second);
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
/* Direct strips over 16-byte vectors with two skipped index slots per vertex. */
void strips_direct_16_byte_skipping(s16 *stream, const Vec4 *vertices, s32 header, s32 mode)
{
    s32 extra;
    s32 count;
    u32 total;
    u32 cull;
    const Vec4 *vertex;
    cull = (u32)-1;
    vertex_desc_set_position_normal(1, 1);
    fn_8024D294(0,9,1,4,0);
    fn_8024D294(0,10,0,4,0);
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
        fn_8024E478(0x98,0,count);
        do {
            vertex = &vertices[*stream++];
            stream += extra + 2;
            {
                f32 x = vertex->x;
                f32 y = vertex->y;
                f32 z = vertex->z;
                GXPosition3f32(x, y, z);
                GXNormal3f32(x, y, z);
            }
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
