typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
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

static inline void GXColor1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;

extern void vertex_desc_set_position_normal_colour(u32 first, u32 second, u32 third);
extern void fn_8024D294(s32 format, s32 attribute, s32 count, s32 type, u8 fraction);
extern void fn_8024DA00(s32 attribute, const void *base, u8 stride);
extern void fn_8024E6DC(s32 mode);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

/* Indexed position+normal+colour strips over 16-byte vertex records (position
 * and normal share the record base, colour at +12). Each stream vertex holds
 * three indices plus `extra` skipped halfwords; only the first index is read
 * and it selects all three attributes.
 * `header` packs the strip count (low 14 bits) and the per-vertex skip
 * (bits 14-15); a negative strip count (reversed winding) takes its cull
 * mode from the first table, a positive one from the second.
 * The stream contract requires nonzero strip and vertex counts. */
void strips_indexed_selfnormal_colour_16_skipping(s16 *stream, const u8 *vertices, s32 header, s32 mode)
{
    u32 total;
    u32 cull;
    s32 extra;
    s32 count;
    s16 index;

    cull = (u32)-1;
    vertex_desc_set_position_normal_colour(3, 3, 3);
    fn_8024D294(0, 9, 1, 4, 0);
    fn_8024D294(0, 10, 0, 4, 0);
    fn_8024D294(0, 11, 1, 5, 0);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    fn_8024DA00(9, vertices, 16);
    fn_8024DA00(10, vertices, 16);
    fn_8024DA00(11, vertices + 12, 16);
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
            GXColor1x16(index);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
