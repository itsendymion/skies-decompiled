typedef void (*Fn801C84ECCallback)(void *context);

typedef struct Fn801C84ECEntry {
    Fn801C84ECCallback callbacks[6];
} Fn801C84ECEntry;

extern Fn801C84ECEntry frame_callback_registry[];

static inline void CallEnterCallbacks(void *context)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[2] != 0) {
            frame_callback_registry[i].callbacks[2](context);
        }
    }
}

/*
 * Calls callback slot 2 of every registry entry, then slot 5 of every entry
 * (eight 0x18-byte entries at frame_callback_registry).
 */
void frame_callbacks_run_2_and_5(void *context)
{
    int i;

    CallEnterCallbacks(context);

    for (i = 0; i < 8; i++) {
        if (frame_callback_registry[i].callbacks[5] != 0) {
            frame_callback_registry[i].callbacks[5](context);
        }
    }
}
