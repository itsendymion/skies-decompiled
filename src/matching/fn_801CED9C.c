extern unsigned int staged_command;
extern unsigned int staged_object_tree;
extern unsigned int staged_motion_link;
extern unsigned int staged_link_shape_motion;
extern float staged_scalar;
extern unsigned int staged_render_flags;

extern void scene_render_layered_pass(void);

/*
 * Stages renderer command 0x02000000 and its arguments in the shared globals,
 * then runs the layered pass scene_render_layered_pass, which clears them again.
 * render_command_draw_staged dispatches the command to command_setup_9b94_with_873bc; the last argument is
 * the render flags word.
 */
void render_command_run_02000000(unsigned int arg0, unsigned int arg1, float arg2, unsigned int arg3, unsigned int arg4) {
    staged_object_tree = arg0;
    staged_command = 0x02000000;
    staged_motion_link = arg1;
    staged_link_shape_motion = arg3;
    staged_scalar = arg2;
    staged_render_flags = arg4;
    scene_render_layered_pass();
}
