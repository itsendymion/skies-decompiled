typedef signed int s32;

typedef struct TexcoordTableBuildNode {
    s32 count;
    void *cursor;
    void *owner;
} TexcoordTableBuildNode;

extern void texcoord_count_ninja_tree(void *arg0, s32 *count, s32 *size);
extern void *arena_allocate_tracked(s32 size);
extern void texcoord_record_ninja_tree(void *arg0, void **cursor, void **end);

void *texcoord_table_build(void *arg0) {
    s32 count;
    s32 size;
    TexcoordTableBuildNode *result;
    void *cursor;
    void *end;

    size = 0;
    count = 0;
    texcoord_count_ninja_tree(arg0, &count, &size);
    if (count == 0 || size == 0) {
        return 0;
    }

    result = arena_allocate_tracked(0xC + count * 0xC + size * 2);
    if (result != 0) {
        cursor = (unsigned char *)result + 0xC;
        end = (unsigned char *)cursor + count * 0xC;
        result->count = count;
        result->cursor = cursor;
        result->owner = arg0;
        texcoord_record_ninja_tree(arg0, &cursor, &end);
    }

    return result;
}
