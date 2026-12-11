typedef unsigned int u32;
typedef signed int s32;

typedef struct VertexSetCountPayload {
    void *field_00;
} VertexSetCountPayload;

typedef struct VertexSetCountNode VertexSetCountNode;

struct VertexSetCountNode {
    u32 flags;
    VertexSetCountPayload *payload;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    VertexSetCountNode *child;
    VertexSetCountNode *next;
};

extern s32 ninja_count_vertices(void *arg0);

void vertex_set_count(VertexSetCountNode *node, s32 *index, s32 *count) {
    s32 value;

    if ((node->flags & 0x8) == 0 && node->payload != 0) {
        value = ninja_count_vertices(node->payload->field_00);
        if (value != 0) {
            *count += value;
            *index += 1;
        }
    }

    if (node->child != 0 && (node->flags & 0x10) == 0) {
        vertex_set_count(node->child, index, count);
    }

    if (node->next != 0) {
        vertex_set_count(node->next, index, count);
    }
}
