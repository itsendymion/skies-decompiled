typedef unsigned int u32;

typedef struct ArenaResizeAnyListArenaNode {
    void *value_00;
    u32 size_04;
    char pad_08[0x10];
    struct ArenaResizeAnyListArenaNode *next_18;
} ArenaResizeAnyListArenaNode;

extern ArenaResizeAnyListArenaNode *arena_list_heads[];
extern char arena_resize_any_list_message[];
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_resize_tracked(ArenaResizeAnyListArenaNode **arena, void *value, u32 size,
                         int mode);

static inline ArenaResizeAnyListArenaNode *find_node(ArenaResizeAnyListArenaNode *node,
                                            void *value) {
    while (node != 0) {
        if (node->value_00 == value) {
            break;
        }
        node = node->next_18;
    }
    return node;
}

void *arena_resize_any_list(void *value, u32 size) {
    ArenaResizeAnyListArenaNode *node;
    u32 node_size;
    int arena_index;

    node = find_node(arena_list_heads[2], value);
    node_size = node == 0 ? 0 : node->size_04;
    if (node_size != 0) {
        arena_index = 2;
    } else {
        node = find_node(arena_list_heads[0], value);
        node_size = node == 0 ? 0 : node->size_04;
        if (node_size != 0) {
            arena_index = 0;
        } else {
            node = find_node(arena_list_heads[1], value);
            node_size = node == 0 ? 0 : node->size_04;
            if (node_size != 0) {
                arena_index = 1;
            } else {
                arena_index = -1;
            }
        }
    }

    if (arena_index == -1) {
        debug_print_compiled_out(arena_resize_any_list_message);
    }

    return arena_resize_tracked(&arena_list_heads[arena_index], value, size, 1);
}
