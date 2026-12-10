typedef signed short s16;

typedef struct Fn800740D0Node {
    char pad_00[0x2C];
    struct Fn800740D0Node *child_2c;
    struct Fn800740D0Node *child_30;
} Fn800740D0Node;

void battle_ninja_tree_count_objects(Fn800740D0Node *node, s16 *count) {
    *count += 1;
    if (node->child_2c != 0) {
        battle_ninja_tree_count_objects(node->child_2c, count);
    }
    if (node->child_30 != 0) {
        battle_ninja_tree_count_objects(node->child_30, count);
    }
}
