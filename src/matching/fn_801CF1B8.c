extern unsigned int staged_command;
extern unsigned int staged_chunk_model;
extern unsigned int staged_render_flags;

extern void scene_render_layered_pass(void);

/*
 * Stages renderer command 0x4 with its handle in the second source slot
 * staged_chunk_model, then runs the layered pass scene_render_layered_pass. render_command_draw_staged
 * dispatches the command to chunk_cpu_draw_model_effect(handle); the last argument is the flags word.
 */
void render_command_run_00000004(unsigned int arg0, unsigned int arg1) {
    staged_chunk_model = arg0;
    staged_command = 0x4;
    staged_render_flags = arg1;
    scene_render_layered_pass();
}
