typedef float f32;
typedef unsigned int u32;

typedef struct RenderDispatch {
    u32 field0;
    u32 field4;
    u32 field8;
    void (*callback)(void *);
} RenderDispatch;

extern RenderDispatch *node_render_dispatch;

extern void motion_setup_first_record(void *arg0, f32 value);
extern void motion_walk_tree(void *arg0);

void motion_set_callback_and_walk(void *arg0, void *arg1, void (*callback)(void), f32 value) {
    motion_setup_first_record(arg1, value);
    node_render_dispatch->callback = (void (*)(void *))callback;
    motion_walk_tree(arg0);
}
