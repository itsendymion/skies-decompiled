typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;
typedef float f32;
typedef unsigned long size_t;
typedef struct TextSetupConsoleFontDisplayState {
    s32 field_00; char pad_04[8]; f32 field_0C; f32 field_10; f32 field_14;
    f32 field_18; f32 field_1C; f32 field_20; f32 field_24;
} TextSetupConsoleFontDisplayState;
extern s32 main_heap, text_heap;
extern void *console_font;
extern u16 console_font_encoding;
extern s32 font_loader_state, text_colour_depth, text_queue_count, text_queue_tail;
extern void *text_queue_head;
extern s32 text_glyph_ring_slot;
extern void *glyph_ring, *font_file;
extern s32 screen_height_pixels, screen_width_pixels;
extern char colour_stack[];
extern TextSetupConsoleFontDisplayState text_style;
extern const f32 lbl_8034BF84, lbl_8034BF88, lbl_8034BF90;
extern void *heap_allocate_zeroed(s32 heap_index, u32 size);
extern void heap_free(s32 heap_index, void *ptr);
extern u16 fn_80234E58(void);
extern void fn_80234F3C(void *arg0, void *arg1);
extern void *memset(void *dest, int value, size_t count);

void text_setup_console_font(void) {
    u32 first_size;
    u32 temp;
    f32 zero;
    f32 one;
    text_glyph_ring_slot = 0;
    font_loader_state = 0;
    font_file = heap_allocate_zeroed(text_heap, 0x13020);
    glyph_ring = heap_allocate_zeroed(text_heap, 0x24000);
    console_font_encoding = fn_80234E58();
    if (console_font_encoding == 1) {
        first_size = 0x90EE4;
        temp = 0x4D000;
    } else {
        temp = 0x3000;
        first_size = 0x10120;
    }
    console_font = heap_allocate_zeroed(main_heap, first_size);
    temp = (u32)heap_allocate_zeroed(main_heap, temp);
    fn_80234F3C(console_font, (void *)temp);
    heap_free(main_heap, (void *)temp);
    one = lbl_8034BF90;
    zero = lbl_8034BF84;
    text_style.field_00 = 0xFFC0C0C0;
    text_style.field_14 = one;
    text_style.field_10 = one;
    text_style.field_18 = zero;
    text_style.field_1C = screen_width_pixels;
    text_style.field_20 = zero;
    text_style.field_24 = screen_height_pixels;
    text_style.field_0C = lbl_8034BF88;
    text_queue_tail = 0;
    text_queue_head = 0;
    text_queue_count = 0;
    text_colour_depth = 0;
    memset(colour_stack, 0, 0x20);
}
