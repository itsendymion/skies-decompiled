typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

/* 16-byte position record; the fourth word is not read here. */
typedef struct StripPosition {
    f32 x, y, z;
    u32 unused;
} StripPosition;

typedef union PPCWGPipe {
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

extern u32 strip_cull_modes_reversed[][5], strip_cull_modes[][5];
extern u32 chunk_draw_layer, frame_vertex_count;
extern void vertex_desc_set_position(u32);
extern void fn_8024D294(u32, u32, int, u32, u8);
extern void fn_8024E6DC(s32);
extern void fn_8024E478(u8, u8, u16);

/* Direct-position strips: each stream index selects a 16-byte position record that is written to the FIFO. */
void strips_direct_16_byte_positions(s16 *stream, const StripPosition *positions, s32 header, s32 mode)
{
    s32 extra;
    s32 count;
    u32 total;
    u32 cull;
    s16 index;
    const StripPosition *position;
    f32 x, y, z;

    cull = (u32)-1;
    vertex_desc_set_position(1);
    fn_8024D294(0, 9, 1, 4, 0);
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
        fn_8024E478(0x98, 0, count);
        do {
            index = *stream++;
            stream += extra;
            position = &positions[index];
            x = position->x;
            y = position->y;
            z = position->z;
            GXPosition3f32(x, y, z);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
