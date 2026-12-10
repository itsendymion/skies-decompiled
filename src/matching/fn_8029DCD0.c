typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position_normal_uv(u32,u32,u32);
extern void fn_8024D294(u32,u32,int,u32,u8);
extern void fn_8024DA00(int,const void *,u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8,u8,u16);

typedef union PPCWGPipe {
    u16 u16;
    u32 u32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

static inline void GXNormal1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

static inline void GXTexCoord1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

/* Submit packed index strips whose position and normal share one index; the
 * texcoord index counts up within each strip. The stream contract requires
 * nonzero strip and vertex counts. */
void strips_indexed_normal_stream_uv_24(float code, s16 *stream, const void *vertices, s32 header, s32 mode)
{
    u32 total;
    s32 extra;
    s32 count;
    u8 format;
    u32 cull;
    u16 texcoord;
    s16 index;

    cull = (u32)-1;
    vertex_desc_set_position_normal_uv(3,3,3);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    /* Callers pass the command code as a float; 65 selects vertex format 2
       (8 fractional texcoord bits), anything else format 3 (10 bits). */
    if (code == 65.0f) {
        format = 2;
        fn_8024D294(2,9,1,4,0);
        fn_8024D294(2,10,0,4,0);
        fn_8024D294(2,13,1,3,8);
    } else {
        format = 3;
        fn_8024D294(3,9,1,4,0);
        fn_8024D294(3,10,0,4,0);
        fn_8024D294(3,13,1,3,10);
    }
    fn_8024DA00(9,vertices,24);
    fn_8024DA00(10,(const u8 *)vertices + 12,24);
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
        fn_8024DA00(13,stream+1,6);
        fn_8024E478(0x98,format,count);
        texcoord = 0;
        do {
            index = *stream++;
            stream += extra + 2;
            GXPosition1x16(index);
            GXNormal1x16(index);
            GXTexCoord1x16(texcoord++);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
