typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 pos[3];
    f32 nrm[3];
    u32 color;
} PosNrmClrVertex;

extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position_normal(u32, u32);
extern void fn_8024D294(u32, u32, int, u32, u8);
extern void fn_8024DA00(int, const void *, u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8, u8, u16);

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

/* Indexed position+normal strips over 28-byte records (normal at +12; the
 * colour word at +24 is not sent).
 * Each stream vertex is one index followed by 2 + `extra` skipped halfwords; the
 * index selects both the position and the normal.
 * `header` packs the strip count (low 14 bits) and the per-vertex skip (bits 14-15);
 * a negative strip count (reversed winding) takes its cull mode from the first table,
 * a positive one from the second. The stream contract requires nonzero counts. */
void strips_indexed_normal_28_skipping(s16 *stream, const PosNrmClrVertex *vertices, s32 header, s32 mode)
{
    u32 total;
    u32 cull;
    s32 extra;
    s32 count;
    s16 index;

    cull = (u32)-1;
    vertex_desc_set_position_normal(3, 3);
    fn_8024D294(0, 9, 1, 4, 0);
    fn_8024D294(0, 10, 0, 4, 0);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    fn_8024DA00(9, vertices->pos, sizeof(PosNrmClrVertex));
    fn_8024DA00(10, vertices->nrm, sizeof(PosNrmClrVertex));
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
            index = *stream++;
            stream += extra + 2;
            GXPosition1x16(index);
            GXNormal1x16(index);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
