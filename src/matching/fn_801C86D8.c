typedef void (*Fn801C86D8Callback)(void *value);

typedef struct FrameCallbacksClearAndHookEntry {
    Fn801C86D8Callback callback_00;
    void *value_04;
    Fn801C86D8Callback callback_08;
    void *value_0C;
    Fn801C86D8Callback callback_10;
    void *value_14;
} FrameCallbacksClearAndHookEntry;

extern FrameCallbacksClearAndHookEntry frame_callback_registry[8];

extern void frame_callbacks_run_1_and_4(void *value);
extern void motion_set_node_callback(void (*callback)(void *value));

void frame_callbacks_clear_and_hook(void) {
    int index;

    for (index = 0; index < 8; index++) {
        frame_callback_registry[index].callback_00 = 0;
        frame_callback_registry[index].value_0C = 0;
        frame_callback_registry[index].value_04 = 0;
        frame_callback_registry[index].callback_10 = 0;
        frame_callback_registry[index].callback_08 = 0;
        frame_callback_registry[index].value_14 = 0;
    }

    motion_set_node_callback(frame_callbacks_run_1_and_4);
}
