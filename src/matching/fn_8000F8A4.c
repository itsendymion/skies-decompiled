extern void *battle_palette_colour(void *arg0, int arg1, int arg2);
extern void ninja_tree_apply_value_forward(void *arg0, int arg1, void *arg2, int arg3, int arg4);

/* Applies primary palette colour `arg1` (a signed index) to the nodes of
   model hierarchy `arg0` that carry mask 0x40. */
void battle_model_apply_palette_colour(void *arg0, void *arg1) {
    void *value = battle_palette_colour(arg1, 0, 0);
    ninja_tree_apply_value_forward(arg0, 0x40, value, -1, 0);
}
