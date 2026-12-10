typedef signed short s16;

typedef struct fn_8010CEF8_obj {
    char pad[0x24];
    void* field_24;
} fn_8010CEF8_obj;

extern void* message_window_to_draw;
extern s16 dialog_window_state;
extern void* window_task_layer;

extern void* arena_allocate_tracked(int size);
extern void arena_free_list0_clone(void* handle);
extern fn_8010CEF8_obj* task_create_after_parent(void* arg0, void (*arg1)(void));
extern void task_call_callback(fn_8010CEF8_obj* arg0);
extern void message_window_task_step(void);

/*
 * Create the dialog window task: a 0xB8-byte dialog block on a task in
 * window_task_layer stepped by message_window_task_step, then run its first step.
 */
fn_8010CEF8_obj* message_window_create_task(void) {
    fn_8010CEF8_obj* node;
    void* payload;

    message_window_to_draw = 0;
    payload = arena_allocate_tracked(0xB8);
    if (payload != 0) {
        node = task_create_after_parent(window_task_layer, message_window_task_step);
        if (node != 0) {
            node->field_24 = payload;
            dialog_window_state = 0;
        } else {
            arena_free_list0_clone(payload);
        }
    }
    /* Retail: node is uninitialised here when the block allocation failed. */
    task_call_callback(node);
    return node;
}
