typedef float f32;
typedef int s32;

typedef struct TextDrawQueuedRecordsNode {
    char pad[0x2C];
    struct TextDrawQueuedRecordsNode* next;
} TextDrawQueuedRecordsNode;

extern void* text_heap;
extern s32 text_queue_count;
extern TextDrawQueuedRecordsNode* text_queue_head;
extern f32 text_pen_x;
extern f32 text_pen_y;
extern f32 text_pen_line_start_x;
extern f32 lbl_8034BF84;
extern f32 lbl_8034BF88;
extern f32 text_style[];

extern void heap_free(void* heap, void* ptr);
extern void text_draw_queued_record(TextDrawQueuedRecordsNode* node);
extern void fn_8024CD94(s32 arg0, s32 arg1);
extern void fn_8024D25C(void);
extern void fn_8024D294(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void render_set_blend_side(s32 arg0, s32 arg1);
extern void render_forget_loaded_state(void);
extern void view_load_screen_projection(void);

/*
 * Draws every queued text record (text_draw_queued_record), frees each node to heap
 * text_heap and empties the queue; restores the default template depth.
 */
void text_draw_queued_records(void) {
    s32 count;
    TextDrawQueuedRecordsNode* current;
    TextDrawQueuedRecordsNode* node;

    if (text_queue_count != 0) {
        f32 zero = lbl_8034BF84;

        count = text_queue_count;
        node = text_queue_head;
        /* Reset the pen position (x, y) and line-start x. */
        text_pen_x = zero;
        text_pen_y = zero;
        text_pen_line_start_x = zero;

        /* Blend presets 8/6 = source alpha / inverse source alpha. */
        render_set_blend_side(0, 8);
        render_set_blend_side(1, 6);
        view_load_screen_projection();
        /* Vertex format 7: direct f32 position (9) and texture 0 (13). */
        fn_8024D25C();
        fn_8024CD94(9, 1);
        fn_8024CD94(13, 1);
        fn_8024D294(7, 9, 1, 4, 0);
        fn_8024D294(7, 13, 1, 4, 0);

        do {
            current = node;

            text_draw_queued_record(current);
            node = current->next;
            heap_free(text_heap, current);
            count--;
        } while (count > 0);

        render_forget_loaded_state();
        text_queue_count = 0;
        /* Template depth back to its default (-1.07f). */
        text_style[3] = lbl_8034BF88;
    }
}
