typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ChunkEditMeasureVertexDistancesInput {
    u8 pad_00[4];
    void *data_04;
} ChunkEditMeasureVertexDistancesInput;

typedef struct ChunkEditMeasureVertexDistancesPath {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    u8 pad_0C[8];
    f32 *distances_14;
    u8 pad_18[0x0C];
    s8 mode_24;
} ChunkEditMeasureVertexDistancesPath;

extern u8 vertex_chunk_stride_words[];

extern s32 chunk_edit_find_chunk(u8 kind, const ChunkEditMeasureVertexDistancesInput *input, s16 **cursor);
extern void *arena_allocate_tracked(s32 size);
extern f32 math_signed_sqrt(f32 value);

s32 chunk_edit_measure_vertex_distances(const ChunkEditMeasureVertexDistancesInput *input, ChunkEditMeasureVertexDistancesPath *path) {
    u16 i;
    s16 count;
    s16 kind;
    u16 scan;
    f32 *point;
    s16 *cursor;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    if (input->data_04 == 0) {
        return 0;
    }

    if (path->distances_14 == 0) {
        for (scan = 0x20; scan < 0x38; scan++) {
            if (chunk_edit_find_chunk((u8)scan, input, &cursor) != 0) {
                scan = 0x39;
            }
        }
        if (scan == 0x38) {
            return 0;
        }
        cursor++;
        kind = *cursor++;
        count = *cursor++;
        cursor++;
        path->distances_14 = arena_allocate_tracked(count << 2);
    }

    if (path->distances_14 == 0) {
        return 0;
    }

    point = (f32 *)cursor;
    for (i = 0; i < count; i++) {
        x = *point++;
        y = *point++;
        z = *point++;
        point += vertex_chunk_stride_words[(u8)kind - 0x20] - 3;
        switch (path->mode_24) {
        case 1:
            path->z_08 = z;
            path->y_04 = y;
            break;
        case 2:
            path->x_00 = x;
            path->y_04 = y;
            break;
        case 3:
            path->x_00 = x;
            path->z_08 = z;
            break;
        case 4:
            break;
        default:
            path->y_04 = y;
            break;
        }
        dx = x - path->x_00;
        dy = y - path->y_04;
        dz = z - path->z_08;
        path->distances_14[i] = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    }
    return 1;
}
