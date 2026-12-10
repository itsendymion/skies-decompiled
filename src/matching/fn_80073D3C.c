typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern void battle_tree_count_nodes(void *node, s16 *out_count);
extern int arena_allocate_filled(void * *out, int size, u8 value);
extern void battle_ninja_trees_swap_models(void *left, void *right, s8 mode, void *scratch, s16 *count);

void battle_ninja_trees_swap_models_with_scratch(void *left, void *right, s8 mode, void * *scratch_out) {
    s16 copied_count;
    s16 allocation_count;

    copied_count = 0;
    if (mode < 2) {
        battle_tree_count_nodes(left, &allocation_count);
        arena_allocate_filled(scratch_out, allocation_count * 4, 0);
    }

    battle_ninja_trees_swap_models(left, right, mode, *scratch_out, &copied_count);
}
