typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct ChunkDrawSendStripsVertex {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0c[0x0C];
    u32 color_18;
} ChunkDrawSendStripsVertex;

extern s32 chunk_draw_face_pass;
extern s32 frame_vertex_count;

extern void fn_8024D25C(void);
extern void fn_8024CD94(u32 attribute, u32 type);
extern void fn_8024D294(u32 format, u32 attribute, u32 count, u32 type, u32 fraction);
extern void fn_8024E6DC(u32 mode);
extern void fn_8024DA00(u32 attribute, void *base, u8 stride);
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

static inline void GXColor1u32(u32 color)
{
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord1x16(u16 index)
{
    GXWGFifo.u16 = index;
}

void chunk_draw_send_strips(s16 *stream, ChunkDrawSendStripsVertex *vertices, s32 count, f32 *normal)
{
    ChunkDrawSendStripsVertex *vertex;
    s32 extra;
    s32 total;
    s16 length;
    s32 front;
    u16 index;

    fn_8024D25C();
    fn_8024CD94(9, 1);
    fn_8024CD94(10, 1);
    fn_8024CD94(11, 1);
    fn_8024CD94(13, 3);
    extra = (count >> 14) & 3;
    count &= 0x3FFF;
    fn_8024D294(7, 9, 1, 4, 0);
    fn_8024D294(7, 10, 0, 4, 0);
    fn_8024D294(7, 11, 1, 5, 0);
    fn_8024D294(7, 13, 1, 3, 8);
    total = 0;
    do {
        length = *stream++;
        if (length < 0) {
            length = -length;
            front = chunk_draw_face_pass;
        } else {
            front = !chunk_draw_face_pass;
        }
        if (front) {
            fn_8024E6DC(1);
        } else {
            fn_8024E6DC(2);
        }
        total += length;
        fn_8024DA00(13, stream + 1, 6);
        fn_8024E478(0x98, 7, length);
        index = 0;
        do {
            vertex = &vertices[*stream++];
            stream += extra + 2;
            {
                f32 x = vertex->x;
                f32 y = vertex->y;
                f32 z = vertex->z;
                u32 color = vertex->color_18;

                GXPosition3f32(x, y, z);
                GXNormal3f32(normal[0], normal[1], normal[2]);
                GXColor1u32(color);
            }
            GXTexCoord1x16(index++);
        } while (--length);
    } while (--count);
    frame_vertex_count += total;
}
