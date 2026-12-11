typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleNinjaCopyFirstChunkVertexInput {
    u8 pad_00[4];
    void* data_04;
} BattleNinjaCopyFirstChunkVertexInput;

typedef struct BattleNinjaCopyFirstChunkVertexVec {
    f32 x, y, z;
} BattleNinjaCopyFirstChunkVertexVec;

extern u8 battle_fragment_vertex_strides[];
extern s32 chunk_edit_find_chunk(u8 kind, const BattleNinjaCopyFirstChunkVertexInput* input, s16** cursor);

/*
 * Copy vertex `index` of the first vertex-array record (kinds
 * 0x20..0x37) in a model stream into `out`. Returns 1 when found,
 * else 0.
 */
s32 battle_ninja_copy_first_chunk_vertex(const BattleNinjaCopyFirstChunkVertexInput* input, BattleNinjaCopyFirstChunkVertexVec* out, s16 index) {
    u16 kind;
    s16* cursor;
    s16 entry;
    s16 count;
    f32* values;
    u16 n;
    if (input->data_04 == 0) {
        return 0;
    }
    for (kind = 0x20; kind < 0x38; kind++) {
        if (chunk_edit_find_chunk((u8)kind, input, &cursor) != 0) {
            /* Found: force the loop to exit (kind becomes 0x3A). */
            kind = 0x39;
        }
    }
    if (kind == 0x38) {
        return 0;
    }
    cursor++;
    entry = *cursor++;
    count = *cursor++;
    cursor++;
    values = (f32*)cursor;
    for (n = 0; n < count; n++) {
        /* Floats per vertex; the table only has entries for kinds 0x20..0x33. */
        u8 stride = battle_fragment_vertex_strides[(u8)entry - 0x20];
        out->x = values[0];
        out->y = values[1];
        out->z = values[2];
        values += 3;
        if (n == index) {
            return 1;
        }
        values += stride - 3;
    }
    return 0;
}
