typedef signed int s32;
typedef unsigned int u32;

extern void* deferred_callback;
extern u32 deferred_callback_argument;

/* Registers a one-shot deferred callback and its argument when the slot is
   empty (returns 1); returns 0 if one is already pending. */
s32 deferred_callback_register(void* arg0, u32 arg1) {
    s32 result = 0;

    if (deferred_callback == 0) {
        deferred_callback = arg0;
        result = 1;
        deferred_callback_argument = arg1;
    }

    return result;
}
