typedef int s32;

extern char font_file_path[];
extern char font_file_info[];
extern void *font_file;
extern s32 font_loader_state;

extern void disc_change_to_saved_directory(void);
extern s32 fn_8023A818(void *arg0, void *arg1);
extern void fn_8023AB88(void *arg0, void *arg1, s32 arg2, s32 arg3, void (*arg4)(void), s32 arg5);
extern void font_read_callback(void);

/*
 * Font loader state 0: opens "FontData.US" from the root directory and
 * starts an async read of 0x13020 bytes into font_file (retried if open fails).
 */
void font_loader_open(void) {
    disc_change_to_saved_directory();
    if (fn_8023A818(font_file_path, font_file_info) != 0) {
        /* DVDReadAsyncPrio(file, buffer, length, offset 0, callback, prio 2). */
        fn_8023AB88(font_file_info, font_file, 0x13020, 0, font_read_callback, 2);
        font_loader_state = 1;
    }
}
