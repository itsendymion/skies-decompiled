typedef signed int s32;

extern s32 battle_two_pass_state[];

void material_set_blend_override(int value);
void motion_draw_tree_set3(void *arg0, void *arg1, float value);

/* Two-pass model draw: sets the material_set_blend_override selector from state words 8/9
   (0x2500 by default) and dispatches motion_draw_tree_set3 (from battle_ext_chara_deferred_draw). */
void battle_two_pass_model_draw(void *arg0, void *arg1, float value) {
    s32 *state = battle_two_pass_state;

    material_set_blend_override((state[8] << 11) | (state[9] << 8));
    motion_draw_tree_set3(arg0, arg1, value);
}
