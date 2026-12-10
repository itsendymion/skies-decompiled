typedef struct Fn8000F2A0Node Fn8000F2A0Node;

struct Fn8000F2A0Node {
    char pad_00[0x2C];
    Fn8000F2A0Node *child_2C;
    Fn8000F2A0Node *child_30;
};

extern int chunk_edit_find_next_chunk(int kind, Fn8000F2A0Node *object,
                       void **current, void **next,
                       int first, int arg5, int arg6);
extern void chunk_edit_write_material_words(Fn8000F2A0Node *object, int value, int channel,
                        int mode, int layer, int unused);

void battle_ninja_tree_apply_colour(Fn8000F2A0Node *root, int mask, void *value,
                 int mode, int flags)
{
    void *current;
    void *next;

    current = 0;
    if (chunk_edit_find_next_chunk(mask, root, &current, &next, 1, 0, 0) != 0) {
        chunk_edit_write_material_words(root, (int)value, mode, flags, 0, 0);
        chunk_edit_write_material_words(root, (int)value, mode, flags, 1, 0);
    }

    if (root->child_2C != 0) {
        battle_ninja_tree_apply_colour(root->child_2C, mask, value, mode, flags);
    }
    if (root->child_30 != 0) {
        battle_ninja_tree_apply_colour(root->child_30, mask, value, mode, flags);
    }
}
