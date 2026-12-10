typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position(s32);
extern void fn_8024D294(s32,s32,s32,s32,u8);
extern void fn_8024DA00(s32,const void *,u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8,u8,u16);
/* Submit packed index strips; each vertex may carry skipped attributes.
 * The stream contract requires nonzero strip and vertex counts. */
void strips_indexed_xyz_12(s16 *stream, const void *positions, s32 header, s32 mode)
{
    u32 total;
    u32 cull;
    s32 extra;
    s32 count;

    cull = (u32)-1;
    vertex_desc_set_position(3);
    fn_8024D294(0,9,1,4,0);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    fn_8024DA00(9,positions,12);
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
            /* Observable 16-bit write to the GX command FIFO. */
            *(volatile u16 *)0xCC008000 = *stream++;
            stream += extra;
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
