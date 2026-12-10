extern void chunk_cpu_draw_model_lit_bank2(void);
extern void shape_draw_tree_with_motion(void *object, void *input, void *resource,
                        void (*callback)(void), float scale);

/* Renderer command helper for render_command_draw_staged: runs the shape_draw_tree_with_motion setup with
   chunk_cpu_draw_model_lit_bank2 installed as the callback. */
void command_setup_9338_with_8ab48(void *object, void *input, void *resource, float scale) {
    shape_draw_tree_with_motion(object, input, resource, chunk_cpu_draw_model_lit_bank2, scale);
}
