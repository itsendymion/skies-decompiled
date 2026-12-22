typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct PanelLabelDrawMode {
    s32 mode_00;
} PanelLabelDrawMode;

typedef struct PanelLabelDrawPanel {
    char pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    char pad_34[0x88];
    PanelLabelDrawMode *mode_BC;
} PanelLabelDrawPanel;

typedef struct PanelLabelDrawEntry12 {
    char pad_00[8];
    void *text_08;
} PanelLabelDrawEntry12;

typedef struct PanelLabelDrawEntry40 {
    void *text_00;
    char pad_04[0x24];
} PanelLabelDrawEntry40;

extern const f32 lbl_8034B408;
extern PanelLabelDrawEntry12 panel_labels[];
extern void *panel_label_second_lines[];
extern PanelLabelDrawEntry40 discovery_entries[];
extern PanelLabelDrawEntry12 item_texts[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 scale);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void panel_label_draw_list_page(s16 x, s16 y, f32 scale);
extern void discovery_names_print_page(s16 x, s16 y, f32 scale);
extern void *actor_find_by_id(u32 id);
extern void render_texture_select_list(void *resource);
extern void screen_rectangle_draw_textured(s16 x0, s16 y0, s16 x1, s16 y1, void *texture, s16 frame, f32 opacity, f32 depth);
extern int field_menu_two_state_mode_word(void);
extern void *field_menu_selected_grid_row(void);
extern s32 discovery_index_for_grid_position(s32 key);
extern void text_queue_at_position(s16 x, s16 y, const char *text);

void panel_label_draw(PanelLabelDrawPanel *panel, f32 scale)
{
    const char *first;
    const char *second;
    void *texture;
    s16 x;
    s16 y;
    PanelLabelDrawMode *mode;
    f32 previous;

    x = (s16)panel->x_2C;
    y = (s16)panel->y_30;
    mode = panel->mode_BC;
    previous = text_style_get_depth();
    text_style_set_depth(scale);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    switch (mode->mode_00) {
    case 0:
        panel_label_draw_list_page(x, y, scale);
        break;
    case 1:
        texture = actor_find_by_id(0x752F);
        if (texture != 0) {
            texture = *(void **)((char *)texture + 0x1CC);
            texture = *(void **)((char *)texture + 0x4);
            texture = *(void **)((char *)texture + 0x20);
            render_texture_select_list(texture);
            screen_rectangle_draw_textured(x + 0x14, y + 0x1C, x + 0x114, y + 0x11C, texture, 0, lbl_8034B408, scale);
        }
        switch (field_menu_two_state_mode_word()) {
        case 0:
            first = panel_labels[(s32)field_menu_selected_grid_row()].text_08;
            second = panel_label_second_lines[(s32)field_menu_selected_grid_row()];
            break;
        case 1:
            first = discovery_entries[discovery_index_for_grid_position((s32)field_menu_selected_grid_row())].text_00;
            second = item_texts[discovery_index_for_grid_position((s32)field_menu_selected_grid_row())].text_08;
            break;
        }
        {
            s32 top;
            s32 left;

            left = x;
            top = y;
            text_queue_at_position(left + 0x14A, top + 0x10, first);
            text_queue_at_position(left + 0x127, top + 0x31, second);
        }
        break;
    case 2:
        discovery_names_print_page(x, y, scale);
        break;
    case 3: {
        const char *first;
        const char *second;

        texture = actor_find_by_id(0x752F);
        if (texture != 0) {
            texture = *(void **)((char *)texture + 0x1CC);
            texture = *(void **)((char *)texture + 0x4);
            texture = *(void **)((char *)texture + 0x20);
            render_texture_select_list(texture);
            screen_rectangle_draw_textured(x + 0x14, y + 0x1C, x + 0x114, y + 0x11C, texture, 0, lbl_8034B408, scale);
        }
        switch (field_menu_two_state_mode_word()) {
        case 0:
            first = panel_labels[(s32)field_menu_selected_grid_row()].text_08;
            second = panel_label_second_lines[(s32)field_menu_selected_grid_row()];
            break;
        case 1:
            first = discovery_entries[discovery_index_for_grid_position((s32)field_menu_selected_grid_row())].text_00;
            second = item_texts[discovery_index_for_grid_position((s32)field_menu_selected_grid_row())].text_08;
            break;
        }
        {
            s32 top;
            s32 left;

            left = x;
            top = y;
            text_queue_at_position(left + 0x14A, top + 0x10, first);
            text_queue_at_position(left + 0x127, top + 0x31, second);
        }
        break;
    }
    }
    text_colour_stack_pop(1);
    text_style_set_depth(previous);
}
