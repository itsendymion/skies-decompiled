typedef void (*Fn801C8634Callback)(void *context);

typedef struct FrameCallbacksRun0And3Entry {
    Fn801C8634Callback callbacks[6];
} FrameCallbacksRun0And3Entry;

extern FrameCallbacksRun0And3Entry frame_callback_registry[];

static inline void CallLeaveCallbacks(void *context)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[0] != 0) {
            frame_callback_registry[i].callbacks[0](context);
        }
    }
}

/*
 * Runs slots 0 and then 3 of every non-null entry in the eight-entry
 * callback registry frame_callback_registry, passing the caller's context. Called by
 * the object draw paths model_draw_with_staged_command, model_draw_blended_motions and model_draw_with_motions.
 */
void frame_callbacks_run_0_and_3(void *context)
{
    int i;

    CallLeaveCallbacks(context);

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[3] != 0) {
            frame_callback_registry[i].callbacks[3](context);
        }
    }
}
