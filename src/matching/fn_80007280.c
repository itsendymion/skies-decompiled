extern void chunk_cpu_draw_model_lit_bank2(void);
extern void shape_draw_tree_blended(void *object, void *input, void *resource,
                        void (*callback)(void), float scale);

void command_setup_9b94_with_8ab48(void *object, void *input, void *resource, float scale) {
    shape_draw_tree_blended(object, input, resource, chunk_cpu_draw_model_lit_bank2, scale);
}
