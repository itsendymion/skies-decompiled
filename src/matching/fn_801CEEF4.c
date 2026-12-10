extern unsigned int staged_command;
extern unsigned int staged_object_tree;
extern unsigned int staged_motion;
extern unsigned int staged_shape_motion;
extern float staged_scalar;
extern unsigned int staged_render_flags;

extern void scene_render_layered_pass(void);

/*
 * Stages renderer command 0x00080000 and its arguments in the shared globals,
 * then runs the layered pass scene_render_layered_pass, which clears them again.
 * render_command_draw_staged dispatches the command to command_setup_9338_with_8ab48; the last argument is
 * the render flags word.
 */
void render_command_run_00080000(unsigned int arg0, unsigned int arg1, unsigned int arg2, float arg3, unsigned int arg4) {
    staged_object_tree = arg0;
    staged_command = 0x00080000;
    staged_motion = arg1;
    staged_shape_motion = arg2;
    staged_scalar = arg3;
    staged_render_flags = arg4;
    scene_render_layered_pass();
}
