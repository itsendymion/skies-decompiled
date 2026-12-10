typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    s16 s16;
    u32 u32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern u32 frame_vertex_count;
extern void vertex_desc_set_position(s32 mode);
extern void fn_8024DA00(s32 attribute, const void *base, u8 stride);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);
void shadow_volume_submit_triangles(s16 *vertices, const void *base, u32 count)
{
    u32 total;

    vertex_desc_set_position(3);
    fn_8024DA00(9, base, 12);
    count &= 0x3FFFu;
    total = count * 3;
    fn_8024E478(0x90, 0, count * 3);
    do {
        GXWGFifo.s16 = vertices[0];
        GXWGFifo.s16 = vertices[1];
        GXWGFifo.s16 = vertices[2];
        vertices += 3;
    } while (--count != 0);
    frame_vertex_count += total;
}
