typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct StatusPanelTextPageRecord {
    u8 kind_00;
    s8 level_01;
    s8 mode_02;
    u8 flag_03;
    u8 rank_04;
    u8 pad_05[3];
    char *text_08;
    u8 pad_0C[4];
    char *text_10;
    u8 pad_14[4];
    char *text_18;
    u8 pad_1C[4];
    char *text_20;
    u8 pad_24[4];
    char *text_28;
    u8 pad_2C[4];
    char *text_30;
    u8 pad_34[4];
    char *text_38;
    u8 pad_3C[0x10];
    char *name_4C;
    char *name_50;
    char *name_54;
    char *text_58;
    char *text_5C;
} StatusPanelTextPageRecord;

typedef struct StatusPanelTextPagePanel {
    u8 pad_00[0x28];
    f32 alpha_28;
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 depth_74;
    u8 pad_78[0x44];
    StatusPanelTextPageRecord *record_BC;
} StatusPanelTextPagePanel;

extern char *status_detail_labels[2];
extern char menu_empty_name[];
extern const f32 lbl_8034B3C0;
extern const f32 lbl_8034B3C8;
extern const f32 lbl_8034B3CC;
extern const f32 lbl_8034B3D4;
extern const f32 lbl_8034B3F0;

extern void status_panel_fill_member_record(StatusPanelTextPageRecord *record, u8 flag, s8 level, s8 mode, u8 kind);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 value);
extern void text_queue_at_position(s16 x, s16 y, char *text);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, char *text, u32 color, s32 flag);

void status_panel_text_page(StatusPanelTextPagePanel *panel) {
    s16 x;
    s16 y;
    StatusPanelTextPageRecord *record;
    f32 depth;
    s32 rank;

    record = panel->record_BC;
    status_panel_fill_member_record(record, record->flag_03, record->level_01, record->mode_02, record->kind_00);
    if (panel->alpha_28 > lbl_8034B3C0) {
        panel->depth_74 = lbl_8034B3CC + (lbl_8034B3CC * (f32)record->level_01 + lbl_8034B3C8);
    } else {
        panel->depth_74 = lbl_8034B3CC * (f32)record->level_01 + lbl_8034B3C8;
    }
    x = (s16)panel->x_2C;
    y = (s16)panel->y_30;
    depth = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_style_set_depth(lbl_8034B3D4 + panel->depth_74);
    switch (record->mode_02) {
    case 0:
        menu_draw_eight_digit_number(x + 139, y + 10, lbl_8034B3F0 + panel->depth_74, record->text_08, 0xFF201008, 0);
        menu_draw_eight_digit_number(x + 269, y + 10, lbl_8034B3F0 + panel->depth_74, record->text_10, 0xFF201008, 0);
        menu_draw_eight_digit_number(x + 139, y + 34, lbl_8034B3F0 + panel->depth_74, record->text_18, 0xFF201008, 0);
        menu_draw_eight_digit_number(x + 269, y + 34, lbl_8034B3F0 + panel->depth_74, record->text_20, 0xFF201008, 0);
        break;
    case 1:
        menu_draw_eight_digit_number(x + 139, y + 10, lbl_8034B3F0 + panel->depth_74, record->text_28, 0xFF201008, 0);
        menu_draw_eight_digit_number(x + 269, y + 10, lbl_8034B3F0 + panel->depth_74, record->text_30, 0xFF201008, 0);
        menu_draw_eight_digit_number(x + 139, y + 34, lbl_8034B3F0 + panel->depth_74, record->text_38, 0xFF201008, 0);
        break;
    case 2:
        if (record->name_4C != 0) {
            text_queue_at_position(x + 50, y + 6, record->name_4C);
        } else {
            text_queue_at_position(x + 50, y + 6, menu_empty_name);
        }
        if (record->name_50 != 0) {
            text_queue_at_position(x + 50, y + 30, record->name_50);
        } else {
            text_queue_at_position(x + 50, y + 30, menu_empty_name);
        }
        break;
    case 3:
        if (record->name_54 != 0) {
            text_queue_at_position(x + 50, y + 6, record->name_54);
        } else {
            text_queue_at_position(x + 50, y + 6, menu_empty_name);
        }
        break;
    case 4:
        text_queue_at_position(x + 28, y + 6, status_detail_labels[0]);
        text_queue_at_position(x + 28, y + 30, status_detail_labels[1]);
        menu_draw_eight_digit_number(x + 272, y + 10, lbl_8034B3F0 + panel->depth_74, record->text_58, 0xFF201008, 0);
        rank = record->rank_04;
        if (rank != 99) {
            menu_draw_eight_digit_number(x + 272, y + 34, lbl_8034B3F0 + panel->depth_74, record->text_5C, 0xFF201008, 0);
        } else {
            text_queue_at_position(x + 188, y + 34, "--------");
        }
        break;
    }
    text_colour_stack_pop(1);
    text_style_set_depth(depth);
}
