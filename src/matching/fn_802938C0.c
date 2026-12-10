typedef void (*RenderNodeCallback)(void *mapped);

extern RenderNodeCallback node_draw_hook;

void motion_set_node_callback(RenderNodeCallback callback) {
    node_draw_hook = callback;
}
