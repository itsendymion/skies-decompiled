typedef void (*Fn801C83B4Callback)(void *value);

typedef struct Fn801C83B4Entry {
    Fn801C83B4Callback callback_00;
    Fn801C83B4Callback callback_04;
    Fn801C83B4Callback callback_08;
    Fn801C83B4Callback callback_0C;
    Fn801C83B4Callback callback_10;
    Fn801C83B4Callback callback_14;
} Fn801C83B4Entry;

typedef struct Fn801C83B4SearchState {
    int index;
} Fn801C83B4SearchState;

extern Fn801C83B4Entry frame_callback_registry[8];
extern const char lbl_802C3BE8[];
extern void debug_print_compiled_out(const char *format, ...);

void frame_callbacks_remove(Fn801C83B4Callback callback) {
    Fn801C83B4SearchState search;

    if (callback == 0) {
        debug_print_compiled_out(lbl_802C3BE8);
    }

    for (search.index = 0; search.index < 8; search.index++) {
        if (frame_callback_registry[search.index].callback_04 == callback) {
            frame_callback_registry[search.index].callback_00 = 0;
            frame_callback_registry[search.index].callback_04 = 0;
            frame_callback_registry[search.index].callback_08 = 0;
            return;
        }
    }

    debug_print_compiled_out(lbl_802C3BE8);
}
