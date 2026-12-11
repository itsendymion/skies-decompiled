typedef struct BattleNinjaTreeWriteMaterialWordNode BattleNinjaTreeWriteMaterialWordNode;

struct BattleNinjaTreeWriteMaterialWordNode {
    char pad_00[0x2C];
    BattleNinjaTreeWriteMaterialWordNode *child_2C;
    BattleNinjaTreeWriteMaterialWordNode *child_30;
};

extern void chunk_edit_write_material_words(BattleNinjaTreeWriteMaterialWordNode *object, int flags, int first,
                        int second, int layer, int unused);

void battle_ninja_tree_write_material_word(BattleNinjaTreeWriteMaterialWordNode *object, int flags, int first, int second)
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
