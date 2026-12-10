typedef int s32;

extern char font_file_info[];
extern s32 main_heap;
extern void *console_font;
extern void *font_file;
extern s32 font_loader_state;

extern void heap_free(s32 heap_index, void *arg1);
extern void font_relocate(void *arg0);
extern void fn_8023A8E0(void *arg0);

/*
 * Font loader state 2: closes FontData.US, relocates the loaded font,
 * frees the secondary buffer and marks the font loaded (state 3).
 */
void font_loader_step_finish(void) {
    void *handle;

    /* DVDClose on the file-info block. */
    fn_8023A8E0(font_file_info);
    font_relocate(font_file);

    handle = console_font;
    if (handle != 0) {
        heap_free(main_heap, handle);
        console_font = 0;
    }

    font_loader_state = 3;
}
