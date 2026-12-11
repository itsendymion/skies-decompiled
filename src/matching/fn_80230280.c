typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ChunkEditCopyVertexPositionsVec3 {
    f32 x;
    f32 y;
    f32 z;
} ChunkEditCopyVertexPositionsVec3;

typedef struct ChunkEditCopyVertexPositionsInput {
    u8 pad_00[4];
    void *data_04;
} ChunkEditCopyVertexPositionsInput;

typedef struct ChunkEditCopyVertexPositionsPayload {
    u8 pad_00[0x20];
    ChunkEditCopyVertexPositionsVec3 *points_20;
} ChunkEditCopyVertexPositionsPayload;

extern int chunk_edit_find_chunk(u8 kind, ChunkEditCopyVertexPositionsInput *input, s16 **cursor);
extern void *arena_allocate_tracked(int size);
extern u8 vertex_chunk_stride_words[];

/*
 * Copies every point of the first vector stream (kinds 0x20..0x37) in `input` into a newly
 * allocated Vec3 array at payload->points_20. Returns 1 when the points were copied, else 0.
 * Retail reads cursor, tag and count unassigned when points_20 is already set on entry.
 */
int chunk_edit_copy_vertex_positions(ChunkEditCopyVertexPositionsInput *input, ChunkEditCopyVertexPositionsPayload *payload) {
    s16 *cursor;
    u16 kind;
    s16 tag;
    s16 count;
    u16 index;
    f32 *point;

    if (input->data_04 == 0) {
        return 0;
    }

    if (payload->points_20 == 0) {
        for (kind = 0x20; kind < 0x38; kind++) {
            if (chunk_edit_find_chunk((u8)kind, input, &cursor) != 0) {
                kind = 0x39;
            }
        }
        if (kind == 0x38) {
            return 0;
        }

        cursor++;
        tag = *cursor++;
        count = *cursor++;
        cursor++;
        payload->points_20 = arena_allocate_tracked(count * 0xC);
    }

    if (payload->points_20 == 0) {
        return 0;
    }

    point = (f32 *)cursor;
    for (index = 0; index < count; index++) {
        u8 stride = vertex_chunk_stride_words[(u8)tag - 0x20];

        payload->points_20[index].x = *point++;
        payload->points_20[index].y = *point++;
        payload->points_20[index].z = *point++;
        point += stride - 3;
    }

    return 1;
}
