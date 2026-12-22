__declspec(section ".sdata2") extern const char discovery_names_print_page_number_format2[];
__declspec(section ".sdata2") extern const char discovery_names_print_page_text[];
__declspec(section ".sdata2") extern const char panel_label_draw_list_page_number_format[];

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct PanelLabelDrawListPageEntry {
    u32 field_00;
    u32 bitmap_04;
    const char *text_08;
} PanelLabelDrawListPageEntry;

typedef struct PanelLabelDrawListPageInner {
    u8 pad_00[0x44];
    s32 count_44;
} PanelLabelDrawListPageInner;

typedef struct PanelLabelDrawListPageSlot {
    PanelLabelDrawListPageInner *inner_00;
} PanelLabelDrawListPageSlot;

typedef struct PanelLabelDrawListPageWorld {
    u8 pad_00[0x24];
    PanelLabelDrawListPageSlot *slot_24;
} PanelLabelDrawListPageWorld;

extern PanelLabelDrawListPageWorld *field_menu_root;
extern PanelLabelDrawListPageEntry panel_labels[];
extern char discovery_names_print_page_number_format1[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 scale);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern s32 field_menu_list_columns(void);
extern s32 field_menu_list_entry_found(s32 column, s32 row, s32 count);

void panel_label_draw_list_page(s16 x, s16 y, f32 scale)
{
    s32 column_x;
    s32 row_y;
    s32 start_x;
    s32 left;
    s32 top;
    s32 row;
    s32 column;
    s16 py;
    s32 index;
    s16 px;
    s16 right;
    s16 bottom;
    s32 offset;
    f32 previous;

    offset = (2 <= field_menu_root->slot_24->inner_00->count_44) ? 2 : 0;
    previous = text_style_get_depth();
    text_style_set_depth(scale);
    top = y;
    left = x;
    row_y = top + 0x20;
    start_x = left + 0x20;
    for (row = 0; row < field_menu_list_columns(); row++) {
        column_x = start_x;
        py = row_y;
        for (column = 0; column < 2; column++) {
            px = column_x;
            if (field_menu_list_entry_found(index = column + offset, row, field_menu_list_columns())) {
                text_add_debug_line(px, py, panel_labels[index * field_menu_list_columns() + row].text_08);
            } else {
                text_style_set_colour(0x40201008);
                text_add_debug_line(px, py, discovery_names_print_page_number_format1);
                text_style_set_colour(0xFF201008);
            }
            column_x += 0xF8;
        }
        row_y += 0x18;
    }
    right = left + 0x1DC;
    bottom = top - 0x18;
    text_add_debug_line(right, bottom, discovery_names_print_page_number_format2, offset / 2 + 1);
    text_queue_at_position(right + 0xC, bottom, discovery_names_print_page_text);
    text_add_debug_line(right + 0x18, bottom, panel_label_draw_list_page_number_format);
    text_colour_stack_pop(1);
    text_style_set_depth(previous);
}
