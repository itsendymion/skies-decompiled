extern void shadow_volume_draw_model(void*);
extern void chunk_cpu_walk_tree_without_motion(void*, void (*)(void*));

void shadow_volume_draw_tree(void* arg0) {
    chunk_cpu_walk_tree_without_motion(arg0, shadow_volume_draw_model);
}
