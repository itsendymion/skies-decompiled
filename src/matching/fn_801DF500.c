typedef signed int s32;
typedef unsigned int u32;

typedef struct VertexSetFillFromTreeRecord {
    void *node;
    void *destination;
    s32 count;
} VertexSetFillFromTreeRecord;

typedef struct VertexSetFillFromTreeData {
    void *encoded;
} VertexSetFillFromTreeData;

typedef struct VertexSetFillFromTreeNode VertexSetFillFromTreeNode;

struct VertexSetFillFromTreeNode {
    u32 flags;
    VertexSetFillFromTreeData *data;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    VertexSetFillFromTreeNode *child;
    VertexSetFillFromTreeNode *next;
};

extern s32 ninja_count_vertices(void *encoded);
extern void *ninja_find_first_vertex_chunk(void *encoded);
extern void vertex_set_copy_positions(VertexSetFillFromTreeRecord *record, s32 count);

void *vertex_set_fill_from_tree(VertexSetFillFromTreeNode *node, void **cursor, void *destination) {
    if ((node->flags & 8) == 0 && node->data != 0) {
        s32 count = ninja_count_vertices(node->data->encoded);

        if (count != 0) {
            void *parsed = ninja_find_first_vertex_chunk(node->data->encoded);

            ((VertexSetFillFromTreeRecord *)*cursor)->node = parsed;
            ((VertexSetFillFromTreeRecord *)*cursor)->destination = destination;
            vertex_set_copy_positions((VertexSetFillFromTreeRecord *)*cursor, 1);
            ((VertexSetFillFromTreeRecord *)*cursor)->count = 0;
            destination = (char *)destination + count * 0x1C;
            *cursor = (char *)*cursor + 0xC;
        }
    }

    if (node->child != 0 && (node->flags & 0x10) == 0) {
        destination = vertex_set_fill_from_tree(node->child, cursor, destination);
    }

    if (node->next != 0) {
        destination = vertex_set_fill_from_tree(node->next, cursor, destination);
    }

    return destination;
}
