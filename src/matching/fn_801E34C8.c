typedef int s32;
typedef unsigned int size_t;

typedef struct TextResetDisplayStateInitState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    float field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
} TextResetDisplayStateInitState;

extern s32 text_colour_depth;
extern s32 text_queue_count;
extern s32 text_queue_tail;
extern s32 text_queue_head;
extern s32 screen_height_pixels;
extern s32 screen_width_pixels;
extern const float lbl_8034BF90;
extern const float lbl_8034BF84;
extern const float lbl_8034BF88;
extern TextResetDisplayStateInitState text_style;
extern unsigned char colour_stack[];

extern void *memset(void *arg0, int arg1, size_t arg2);

void text_reset_display_state(void) {
    float field_18_20;
    float field_10_14;

    field_10_14 = lbl_8034BF90;
    field_18_20 = lbl_8034BF84;
    text_style.field_00 = -0x3F3F40;
    text_style.field_14 = field_10_14;
    text_style.field_10 = field_10_14;
    text_style.field_18 = field_18_20;
    text_style.field_1C = screen_width_pixels;
    text_style.field_20 = field_18_20;
    text_style.field_24 = screen_height_pixels;
    text_style.field_0C = lbl_8034BF88;
    text_queue_tail = 0;
    text_queue_head = 0;
    text_queue_count = 0;
    text_colour_depth = 0;
    memset(colour_stack, 0, 0x20);
}
