typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn801E86A0Stream {
    u32 field_0;
    s16 *records;
} Fn801E86A0Stream;

typedef struct Fn801E86A0Node Fn801E86A0Node;

struct Fn801E86A0Node {
    u32 flags;
    Fn801E86A0Stream *stream;
};

typedef struct Fn801E86A0Links {
    Fn801E86A0Node *child;
    Fn801E86A0Node *next;
} Fn801E86A0Links;

#define NODE_LINKS(node) \
    ((Fn801E86A0Links *)((u8 *)(node) + 0x2C))

extern s16 *ninja_find_first_chunk(void *input, s16 target);
extern s16 *ninja_find_chunk_after_first(s16 *cursor, s16 target);

void texcoord_clear_ninja_tree_flags(Fn801E86A0Node *input) {
    Fn801E86A0Node *node = input;
    s16 *cursor;
    Fn801E86A0Node *node1;

    if (node->stream != 0 && (node->flags & 0x8U) == 0) {
        cursor = ninja_find_first_chunk(node->stream->records, 8);
        while (cursor != 0) {
            *cursor &= ~0x3000;
            cursor = ninja_find_chunk_after_first(cursor, 8);
        }
    }

    node1 = NODE_LINKS(node)->child;
    if (node1 != 0 && (node->flags & 0x10U) == 0) {
        Fn801E86A0Node *node2;
        Fn801E86A0Node *node3;

        if (node1->stream != 0 && (node1->flags & 0x8U) == 0) {
            cursor = ninja_find_first_chunk(node1->stream->records, 8);
            while (cursor != 0) {
                *cursor &= ~0x3000;
                cursor = ninja_find_chunk_after_first(cursor, 8);
            }
        }

        node2 = NODE_LINKS(node1)->child;
        if (node2 != 0 && (node1->flags & 0x10U) == 0) {
            if (node2->stream != 0 &&
                (node2->flags & 0x8U) == 0) {
                cursor = ninja_find_first_chunk(node2->stream->records, 8);
                while (cursor != 0) {
                    *cursor &= ~0x3000;
                    cursor = ninja_find_chunk_after_first(cursor, 8);
                }
            }

            if (NODE_LINKS(node2)->child != 0 &&
                (node2->flags & 0x10U) == 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node2)->child);
            }

            if (NODE_LINKS(node2)->next != 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node2)->next);
            }
        }

        node3 = NODE_LINKS(node1)->next;
        if (node3 != 0) {
            if (node3->stream != 0 &&
                (node3->flags & 0x8U) == 0) {
                cursor = ninja_find_first_chunk(node3->stream->records, 8);
                while (cursor != 0) {
                    *cursor &= ~0x3000;
                    cursor = ninja_find_chunk_after_first(cursor, 8);
                }
            }

            if (NODE_LINKS(node3)->child != 0 &&
                (node3->flags & 0x10U) == 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node3)->child);
            }

            if (NODE_LINKS(node3)->next != 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node3)->next);
            }
        }
    }

    node1 = NODE_LINKS(node)->next;
    if (node1 != 0) {
        Fn801E86A0Node *node2;
        Fn801E86A0Node *node3;

        if (node1->stream != 0 && (node1->flags & 0x8U) == 0) {
            cursor = ninja_find_first_chunk(node1->stream->records, 8);
            while (cursor != 0) {
                *cursor &= ~0x3000;
                cursor = ninja_find_chunk_after_first(cursor, 8);
            }
        }

        node2 = NODE_LINKS(node1)->child;
        if (node2 != 0 && (node1->flags & 0x10U) == 0) {
            if (node2->stream != 0 &&
                (node2->flags & 0x8U) == 0) {
                cursor = ninja_find_first_chunk(node2->stream->records, 8);
                while (cursor != 0) {
                    *cursor &= ~0x3000;
                    cursor = ninja_find_chunk_after_first(cursor, 8);
                }
            }

            if (NODE_LINKS(node2)->child != 0 &&
                (node2->flags & 0x10U) == 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node2)->child);
            }

            if (NODE_LINKS(node2)->next != 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node2)->next);
            }
        }

        node3 = NODE_LINKS(node1)->next;
        if (node3 != 0) {
            if (node3->stream != 0 &&
                (node3->flags & 0x8U) == 0) {
                cursor = ninja_find_first_chunk(node3->stream->records, 8);
                while (cursor != 0) {
                    *cursor &= ~0x3000;
                    cursor = ninja_find_chunk_after_first(cursor, 8);
                }
            }

            if (NODE_LINKS(node3)->child != 0 &&
                (node3->flags & 0x10U) == 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node3)->child);
            }

            if (NODE_LINKS(node3)->next != 0) {
                texcoord_clear_ninja_tree_flags(NODE_LINKS(node3)->next);
            }
        }
    }
}
