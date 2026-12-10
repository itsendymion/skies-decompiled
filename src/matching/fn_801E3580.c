typedef int s32;

extern s32 main_heap;
extern s32 text_heap;
extern void *console_font;
extern s32 font_loader_state;
extern s32 text_glyph_ring_slot;
extern void *glyph_ring;
extern void *font_file;

extern void heap_free(s32 heap_index, void *arg1);

/*
 * Frees the font buffer, the 0x24000-byte buffer and the secondary
 * allocation from text_setup_console_font, and resets the font loader to state 0.
 */
void font_free_all(void) {
    void *handle;

    handle = font_file;
    if (handle != 0) {
        heap_free(text_heap, handle);
        font_file = 0;
    }

    handle = glyph_ring;
    if (handle != 0) {
        heap_free(text_heap, handle);
        glyph_ring = 0;
    }

    handle = console_font;
    if (handle != 0) {
        heap_free(main_heap, handle);
        console_font = 0;
    }

    text_glyph_ring_slot = 0;
    font_loader_state = 0;
}
