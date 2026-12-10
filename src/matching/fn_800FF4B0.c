typedef unsigned int u32;

extern u32 deferred_callback_argument;
extern void (*deferred_callback)(u32);

/* Runs and clears the deferred callback registered by deferred_callback_register; main
   calls it while mode main_mode is 6. */
void deferred_callback_run(void) {
    if (deferred_callback != 0) {
        deferred_callback(deferred_callback_argument);
        deferred_callback = 0;
    }
}
