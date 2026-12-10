typedef unsigned int u32;

typedef struct ArenaNode801E13B0 {
    void *value_00;
    u32 size_04;
    char pad_08[0x10];
    struct ArenaNode801E13B0 *next_18;
} ArenaNode801E13B0;

extern ArenaNode801E13B0 *arena_list_heads[];
extern char lbl_802C46C0[];
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_resize_tracked(ArenaNode801E13B0 **arena, void *value, u32 size,
                         int mode);

static inline ArenaNode801E13B0 *find_node(ArenaNode801E13B0 *node,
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
    ArenaNode801E13B0 *node;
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
        debug_print_compiled_out(lbl_802C46C0);
    }

    return arena_resize_tracked(&arena_list_heads[arena_index], value, size, 1);
}
