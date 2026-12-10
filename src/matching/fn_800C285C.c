extern void marker_frame_draw_large(void* object);

/* Marker draw mode 2 (menu_node_draw_object_marker): calls marker_frame_draw_large and drops its f32
 * result (the callee is declared void here). */
void marker_draw_mode2(void* object) {
    marker_frame_draw_large(object);
}
