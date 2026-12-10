extern int actor_step_motion_and_texture(void* arg0, int arg1, int arg2);

/* Route update: simple draw (marks wrapped) and animation-index step. */
int route_update_simple_draw_and_animate(void* arg0) {
    return actor_step_motion_and_texture(arg0, 1, 0);
}
