extern void chunk_draw_lights_behind_camera(void);
extern void chunk_draw_model_callback(void);
extern void chunk_cpu_walk_tree_without_motion(void *, void (*)(void));
extern void render_forget_loaded_state(void);

extern int chunk_draw_face_pass;

/* Draw a model hierarchy twice with the default lights; chunk_draw_face_pass
 * flips the per-strip cull choice in chunk_draw_send_strips, so each pass draws one
 * face orientation. */
void chunk_draw_model_two_sided(void *arg) {
    chunk_draw_lights_behind_camera();
    chunk_draw_face_pass = 0;
    chunk_cpu_walk_tree_without_motion(arg, chunk_draw_model_callback);
    chunk_draw_face_pass = 1;
    chunk_cpu_walk_tree_without_motion(arg, chunk_draw_model_callback);
    render_forget_loaded_state();
}
