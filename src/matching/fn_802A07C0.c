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

static inline void GXTexCoord2s16(s16 s, s16 t)
{
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct PosClrVertex {
    Vec3 pos;
    u32 color;
} PosClrVertex;

extern u32 strip_cull_modes_reversed[][5];
extern u32 strip_cull_modes[][5];
extern u32 chunk_draw_layer;
extern u32 frame_vertex_count;

extern void fn_8024D25C(void);
extern void fn_8024CD94(u32 attribute, u32 type);
extern void fn_8024D294(u32 format, u32 attribute, int count, u32 type, u8 fraction);
extern void fn_8024DA00(int attribute, const void *base, u8 stride);
extern void fn_8024E6DC(s32 mode);
extern void fn_8024E478(u8 primitive, u8 format, u16 count);

/* Start of the packed-colour column of a vertex record array. */
static inline const u32 *ColorColumn(const PosClrVertex *vertices)
{
    return &vertices->color;
}

/* Packed colour word of record `index` from a colour column. */
static inline u32 ColorAt(const u32 *colors, s16 index)
{
    return *(const u32 *)((u32)colors + index * sizeof(PosClrVertex));
}

/* Indexed position strips over 16-byte vertex records (position + packed
 * ARGB8888 colour); the normal array aliases the record base with the same
 * stride. The packed colour is sent as two direct s16 texcoord pairs:
 * TEX0 = (byte 2, byte 1) and TEX1 = (byte 0, byte 3) of the word.
 * `header` packs the strip count (low 14 bits) and the per-vertex skip
 * (bits 14-15); a negative strip count takes its cull mode from the first
 * table, a positive one from the second. The stream contract requires
 * nonzero strip and vertex counts. */
void strips_indexed_selfnormal_packed_uv_16(s16 *stream, const PosClrVertex *vertices, s32 header, s32 mode)
{
    const u32 *colors;
    s32 extra;
    s32 count;
    s32 length;
    s16 index;
    u32 packed;
    u32 total;
    u32 cull;

    cull = (u32)-1;
    fn_8024D25C();
    fn_8024CD94(9, 3);
    fn_8024CD94(10, 3);
    fn_8024CD94(13, 1);
    fn_8024CD94(14, 1);
    fn_8024D294(4, 9, 1, 4, 0);
    fn_8024D294(4, 10, 0, 4, 0);
    fn_8024D294(4, 13, 1, 3, 8);
    fn_8024D294(4, 14, 1, 3, 8);
    extra = (header >> 14) & 3;
    header &= 0x3FFF;
    total = 0;
    fn_8024DA00(9, &vertices->pos, sizeof(PosClrVertex));
    fn_8024DA00(10, &vertices->pos, sizeof(PosClrVertex));
    colors = ColorColumn(vertices);
    do {
        length = *stream++;
        if (length < 0) {
            count = -length;
            if (cull != strip_cull_modes_reversed[mode][chunk_draw_layer]) {
                cull = strip_cull_modes_reversed[mode][chunk_draw_layer];
                fn_8024E6DC(cull);
            }
        } else {
            if (cull != strip_cull_modes[mode][chunk_draw_layer]) {
                cull = strip_cull_modes[mode][chunk_draw_layer];
                fn_8024E6DC(cull);
            }
            count = length;
        }
        total += count;
        fn_8024E478(0x98, 4, count);
        do {
            index = *stream++;
            stream += extra;
            GXPosition1x16(index);
            GXNormal1x16(index);
            packed = ColorAt(colors, index);
            GXTexCoord2s16((packed >> 8) & 0xFF, (packed >> 16) & 0xFF);
            GXTexCoord2s16(packed >> 24, packed & 0xFF);
        } while (--count != 0);
    } while (--header != 0);
    frame_vertex_count += total;
}
