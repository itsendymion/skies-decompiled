typedef struct Fn8003266CNode Fn8003266CNode;

struct Fn8003266CNode {
    char pad_00[0x2C];
    Fn8003266CNode *child_2C;
    Fn8003266CNode *child_30;
};

extern void chunk_edit_write_material_words(Fn8003266CNode *object, int flags, int first,
                        int second, int layer, int unused);

void battle_ninja_tree_write_material_word(Fn8003266CNode *object, int flags, int first, int second)
{
    if (object != 0) {
        chunk_edit_write_material_words(object, flags, first, second, 3, 0x11);
    }

    if (object->child_2C != 0) {
        battle_ninja_tree_write_material_word(object->child_2C, flags, first, second);
    }
    if (object->child_30 != 0) {
        battle_ninja_tree_write_material_word(object->child_30, flags, first, second);
    }
}
