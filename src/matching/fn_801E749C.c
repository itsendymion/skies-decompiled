typedef float f32;

extern f32 deferred_model_script_vector[4];

/*
 * Publishes the four-float vector that model_draw_with_staged_command passes to deferred_record_model
 * for render kinds 5..8.
 */
void deferred_publish_four_floats(f32 *arg0) {
    deferred_model_script_vector[0] = arg0[0];
    deferred_model_script_vector[1] = arg0[1];
    deferred_model_script_vector[2] = arg0[2];
    deferred_model_script_vector[3] = arg0[3];
}
