typedef signed int s32;
typedef unsigned char u8;

typedef struct ModelUvTableBuildBlock {
    s32 recordCount;
    void *records;
    void *owner;
} ModelUvTableBuildBlock;

extern void ninja_tree_count_uvs(void *owner, s32 *recordCount, s32 *offsetCount);
extern void ninja_tree_record_uvs(void *owner, void **writeStart, void **writeEnd);
extern void *arena_allocate_tracked(s32 size);

ModelUvTableBuildBlock *model_uv_table_build(void *owner) {
    s32 recordCount;
    s32 offsetCount;
    ModelUvTableBuildBlock *block;
    void *writeStart;
    void *writeEnd;

    offsetCount = 0;
    recordCount = 0;
    ninja_tree_count_uvs(owner, &recordCount, &offsetCount);

    if (recordCount == 0 || offsetCount == 0) {
        return 0;
    }

    block = arena_allocate_tracked(12 + recordCount * 12 + offsetCount * 2);
    if (block != 0) {
        writeStart = block + 1;
        writeEnd = (u8 *)writeStart + recordCount * 12;
        block->recordCount = recordCount;
        block->records = writeStart;
        block->owner = owner;
        ninja_tree_record_uvs(owner, &writeStart, &writeEnd);
    }

    return block;
}
