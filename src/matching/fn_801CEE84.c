extern unsigned int staged_command;
extern unsigned int staged_object_tree;
extern unsigned int staged_motion_link;
extern float staged_scalar;
extern unsigned int staged_render_flags;

extern void scene_render_layered_pass(void);

/*
 * Stages renderer command 0x00200000 and its arguments in the shared globals,
 * then runs the layered pass scene_render_layered_pass, which clears them again.
 * render_command_draw_staged dispatches the command to motion_draw_tree_linked_set2; the last argument is
 * the render flags word.
 */
void render_command_run_00200000(unsigned int arg0, unsigned int arg1, float arg2, unsigned int arg3) {
    staged_object_tree = arg0;
    staged_command = 0x00200000;
    staged_motion_link = arg1;
    staged_scalar = arg2;
    staged_render_flags = arg3;
    scene_render_layered_pass();
}
