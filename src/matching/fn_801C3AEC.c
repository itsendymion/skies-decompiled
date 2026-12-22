typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern char menu_draw_mode_number_text[8];
extern const f32 lbl_8034BBB0;

extern void text_queue_at_position(s32 x, s32 y, char *text);
extern void text_queue_number(s32 x, s32 y, s32 mode, u32 packed);

void menu_draw_mode_number(s32 mode, u32 packed, f32 x, f32 y)
{
    u32 id;

    if (mode < 0) {
        text_queue_at_position((s32)x, (s32)y, menu_draw_mode_number_text);
        id = packed & 0xFFF0;
        id = (packed & 0xF) + id;
        id--;
        text_queue_number((s32)(lbl_8034BBB0 + x), (s32)y, -mode, (u16)id);
    } else if (mode == 0) {
        text_queue_number((s32)x, (s32)y, mode, packed);
    } else {
        text_queue_number((s32)x, (s32)y, mode, packed);
    }
}
