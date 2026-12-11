typedef void (*Fn801C8590Callback)(void *context);

typedef struct FrameCallbacksRun1And4Entry {
    Fn801C8590Callback callbacks[6];
} FrameCallbacksRun1And4Entry;

extern FrameCallbacksRun1And4Entry frame_callback_registry[];

static inline void CallStepCallbacks(void *context)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[1] != 0) {
            frame_callback_registry[i].callbacks[1](context);
        }
    }
}

/*
 * Runs slots 1 and then 4 of every non-null entry in the eight-entry
 * callback registry frame_callback_registry, passing the caller's context. Installed
 * as the renderer callback by frame_callbacks_clear_and_hook (via motion_set_node_callback).
 */
void frame_callbacks_run_1_and_4(void *context)
{
    int i;

    CallStepCallbacks(context);

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[4] != 0) {
            frame_callback_registry[i].callbacks[4](context);
        }
    }
}
