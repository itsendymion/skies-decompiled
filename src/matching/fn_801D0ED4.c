extern int reset_in_progress;
extern int deferred_list_recorded;
extern void *deferred_arena_size;

extern void fn_8024DE18(void);
extern void fn_8024DE74(void);
extern void display_list_open_recording(void *arg0, void *arg1, void *arg2);
extern void display_list_open_first_recording(void *arg0, void *arg1, void *arg2);

/*
 * Opens a GX display-list recording ("NGDL") at `arg0` in the deferred
 * arena. The first recording since the arena reset invalidates the whole
 * arena size (deferred_arena_size); later ones use `arg1`. A null or aborted
 * buffer only publishes the mode. Same as scene_render_layered_pass's stream helper.
 */
void deferred_open_recording(void *arg0, void *arg1, void *arg2) {
    /* abort flag: record nothing */
    if (reset_in_progress != 0) {
        arg0 = 0;
    }

    if (arg0 != 0) {
        fn_8024DE18();
        /* first recording since deferred_reset_arena reset the arena */
        if (deferred_list_recorded == 0) {
            display_list_open_first_recording(arg0, deferred_arena_size, arg2);
            deferred_list_recorded = 1;
        } else {
            display_list_open_recording(arg0, arg1, arg2);
        }
        fn_8024DE74();
    } else {
        display_list_open_first_recording(arg0, arg1, arg2);
    }
}
