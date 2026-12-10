extern unsigned int staged_command;
extern unsigned int staged_object_tree;
extern unsigned int staged_render_flags;

extern void scene_render_layered_pass(void);

/*
 * Stages renderer command 0x80 and its arguments in the shared globals,
 * then runs the layered pass scene_render_layered_pass, which clears them again.
 * render_command_draw_staged dispatches the command to chunk_cpu_draw_tree_lit_bank2(object); the last argument is
 * the render flags word.
 */
void render_command_run_00000080(unsigned int arg0, unsigned int arg1) {
    staged_object_tree = arg0;
    staged_command = 0x80;
    staged_render_flags = arg1;
    scene_render_layered_pass();
}
