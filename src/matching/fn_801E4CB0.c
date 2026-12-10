extern int actor_draw_state_latched;
extern int model_draw_current_handle;
extern char deferred_model_script_vector[];

extern void model_chunk_skip_ninja_header(int *arg0);
extern void frame_callbacks_run_0_and_3(int arg0);
extern void frame_callbacks_run_2_and_5(int arg0);
extern void render_command_run_00000020(int arg0, int arg1);
extern void render_command_run_00000010(int arg0, int arg1);
extern void render_command_run_00000080(int arg0, int arg1);
extern void render_command_run_00000040(int arg0, int arg1);
extern void deferred_record_model(int arg0, void *arg1);

/*
 * Runs the model render command selected by kind for a handle, between the
 * registry hooks 0/3 and 2/5. Kinds 5..8 use the deferred_model_script_vector vector.
 */
void model_draw_with_staged_command(int arg0, int arg1) {
    int local = arg1;

    model_draw_current_handle = arg1;
    model_chunk_skip_ninja_header(&local);
    /* Shift kinds >= 5 down unless the actor_draw_state_latched sentinel is -1. */
    if ((arg0 & 0x7F) >= 5 && actor_draw_state_latched != -1) {
        arg0 -= 5;
    }
    frame_callbacks_run_0_and_3(local);

    switch (arg0 & 0x7F) {
    /* Commands 0x20, 0x10, 0x80 and 0x40 through scene_render_layered_pass. */
    case 0:
        render_command_run_00000020(local, arg0);
        break;
    case 1:
        render_command_run_00000010(local, arg0);
        break;
    case 2:
        render_command_run_00000080(local, arg0);
        break;
    case 3:
        render_command_run_00000040(local, arg0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        deferred_record_model(local, deferred_model_script_vector);
        break;
    }

    frame_callbacks_run_2_and_5(local);
}
