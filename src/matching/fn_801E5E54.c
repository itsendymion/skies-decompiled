extern int actor_step_motion_and_texture(void* arg0, int arg1, int arg2);

/* Route update: detailed draw and float-frame advance, no animation step. */
int route_update_detailed_draw_and_advance(void* arg0) {
    return actor_step_motion_and_texture(arg0, 0, 1);
}
