typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn801DF500Record {
    void *node;
    void *destination;
    s32 count;
} Fn801DF500Record;

typedef struct Fn801DF500Data {
    void *encoded;
} Fn801DF500Data;

typedef struct Fn801DF500Node Fn801DF500Node;

struct Fn801DF500Node {
    u32 flags;
    Fn801DF500Data *data;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    Fn801DF500Node *child;
    Fn801DF500Node *next;
};

extern s32 ninja_count_vertices(void *encoded);
extern void *ninja_find_first_vertex_chunk(void *encoded);
extern void vertex_set_copy_positions(Fn801DF500Record *record, s32 count);

void *vertex_set_fill_from_tree(Fn801DF500Node *node, void **cursor, void *destination) {
    if ((node->flags & 8) == 0 && node->data != 0) {
        s32 count = ninja_count_vertices(node->data->encoded);

        if (count != 0) {
            void *parsed = ninja_find_first_vertex_chunk(node->data->encoded);

            ((Fn801DF500Record *)*cursor)->node = parsed;
            ((Fn801DF500Record *)*cursor)->destination = destination;
            vertex_set_copy_positions((Fn801DF500Record *)*cursor, 1);
            ((Fn801DF500Record *)*cursor)->count = 0;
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
