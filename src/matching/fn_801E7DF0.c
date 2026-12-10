typedef unsigned char u8;

extern void texcoord_clear_ninja_tree_flags(void* inner);

void texcoord_clear_tree_flags(void* object) {
    texcoord_clear_ninja_tree_flags((u8*)object + 8);
}
