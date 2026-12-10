extern void battle_ninja_tree_write_material_word(void* object, unsigned int flags, int first, int second);

/* Wrapper for battle_ninja_tree_write_material_word, the recursive hierarchy tint/colour walk
   (callers pass 0xFFFFFF00 | alpha, -1, 0). */
void battle_ninja_tree_write_material_word_forward(void* object, unsigned int flags, int first, int second) {
    battle_ninja_tree_write_material_word(object, flags, first, second);
}
