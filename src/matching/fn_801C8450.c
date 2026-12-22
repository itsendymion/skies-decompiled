typedef void (*Fn801C8450Callback)(void *value);

typedef struct FrameCallbacksAddEntry {
    void *value_00;
    Fn801C8450Callback callback_04;
    void *value_08;
    void *value_0C;
    void *value_10;
    void *value_14;
} FrameCallbacksAddEntry;

typedef struct EntrySearchState {
    int index;
} EntrySearchState;

extern FrameCallbacksAddEntry frame_callback_registry[8];
extern const char frame_callbacks_add_message[];
extern void debug_print_compiled_out(const char *format, ...);

void frame_callbacks_add(Fn801C8450Callback callback) {
    EntrySearchState search;

    if (callback == 0) {
        debug_print_compiled_out(frame_callbacks_add_message);
    }

    for (search.index = 0; search.index < 8; search.index++) {
        if (frame_callback_registry[search.index].callback_04 == 0) {
            frame_callback_registry[search.index].value_00 = 0;
            frame_callback_registry[search.index].callback_04 = callback;
            frame_callback_registry[search.index].value_08 = 0;
            return;
        }
    }

    debug_print_compiled_out(frame_callbacks_add_message);
}
