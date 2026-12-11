typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct StatusDrawFourValueRowPanel {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 depth_74;
} StatusDrawFourValueRowPanel;

extern const f32 lbl_8034B444;

extern s32 status_column_value_kind2(s32 index);
extern s32 status_column_value_kind3(s32 index);
extern s32 status_column_value_kind6(s32 index);
extern s32 status_column_value_kind4(s32 index);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 z, s32 value, u32 color, s32 flag);

void status_draw_four_value_row(StatusDrawFourValueRowPanel *panel, s32 index)
{
    s16 y;
    s16 x;
    s32 value;

    x = (s16)panel->x_2C;
    y = (s16)panel->y_30;
    value = (index == -1) ? 0 : status_column_value_kind2(index);
    menu_draw_eight_digit_number((f32)(x + 0x33), (f32)(y + 0x22), lbl_8034B444 + panel->depth_74, value, 0xFF201008, 0);
    value = (index == -1) ? 0 : status_column_value_kind3(index);
    menu_draw_eight_digit_number((f32)(x + 0x7B), (f32)(y + 0x22), lbl_8034B444 + panel->depth_74, value, 0xFF201008, 0);
    value = (index == -1) ? 0 : status_column_value_kind6(index);
    menu_draw_eight_digit_number((f32)(x + 0xC3), (f32)(y + 0x22), lbl_8034B444 + panel->depth_74, value, 0xFF201008, 0);
    value = (index == -1) ? 0 : status_column_value_kind4(index);
    menu_draw_eight_digit_number((f32)(x + 0x10B), (f32)(y + 0x22), lbl_8034B444 + panel->depth_74, value, 0xFF201008, 0);
}
