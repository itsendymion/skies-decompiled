typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipStatusDrawPanelText {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} ShipStatusDrawPanelText;

typedef struct ShipStatusDrawPanelMenu {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x3C - 0x34];
    f32 depth_3C;
    u8 pad_40[0x74 - 0x40];
    f32 base_74;
    f32 left_78;
    u32 flags_7C;
    u32 flags_80;
    u8 pad_84[0x8C - 0x84];
    f32 width_8C;
    f32 extra_90;
} ShipStatusDrawPanelMenu;

typedef struct ShipStatusDrawPanelRecord {
    u8 pad_00[0x20];
    s32 value_20;
} ShipStatusDrawPanelRecord;

typedef struct ShipStatusDrawPanelGlobal {
    u8 pad_00[4];
    void *party_04;
    ShipStatusDrawPanelRecord *record_08;
} ShipStatusDrawPanelGlobal;

extern ShipStatusDrawPanelGlobal menu_screen_table;
extern void *field_menu_sprites3;
extern const f32 lbl_8034B428;
__declspec(section ".sdata2") extern const char ship_status_draw_panel_text[];

extern s32 ship_stats_active_selectors(s8 *output);
extern s32 ship_stats_value_1a_capped_99(void *party, s8 *selection);
extern s32 ship_stats_value_18_capped_99(void *party, s8 *selection);
extern ShipStatusDrawPanelText *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_emit_menu_fourth(void *text, f32 depth, f32 left, u32 flags_a, u32 flags_b, f32 scale, f32 amount);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 mode);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void *text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_colour_stack_pop(s32 amount);

void ship_status_draw_panel(ShipStatusDrawPanelMenu *menu)
{
    s8 selection[0x18];
    ShipStatusDrawPanelText *text;
    s16 x;
    s16 y;
    s32 text_x;
    void *party;
    ShipStatusDrawPanelRecord *record;
    s32 text_y;
    f32 depth;
    f32 saved;
    f32 scale;
    f32 amount;

    ship_stats_active_selectors(selection);
    x = menu->x_2C;
    y = menu->y_30;
    depth = lbl_8034B428 + menu->base_74;
    party = menu_screen_table.party_04;
    record = menu_screen_table.record_08;

    text = sprite_file_find_group(field_menu_sprites3, 0x19);
    text_x = x + 0x1C;
    text_y = y + 0x1E;
    text->x_14 = (f32)text_x;
    text->y_18 = (f32)text_y;
    scale = menu->depth_3C;
    amount = menu->width_8C + menu->extra_90;
    sprite_group_emit_menu_fourth(text, depth, menu->left_78, menu->flags_80, menu->flags_7C, scale, amount);

    text = sprite_file_find_group(field_menu_sprites3, 0x55);
    text->x_14 = (f32)(x + 0xA0);
    text->y_18 = (f32)text_y;
    scale = menu->depth_3C;
    amount = menu->width_8C + menu->extra_90;
    sprite_group_emit_menu_fourth(text, depth, menu->left_78, menu->flags_80, menu->flags_7C, scale, amount);

    text = sprite_file_find_group(field_menu_sprites3, 0x26);
    text_y = y + 0x22;
    text->x_14 = (f32)(x + 0x34);
    text->y_18 = (f32)text_y;
    scale = menu->depth_3C;
    amount = menu->width_8C + menu->extra_90;
    sprite_group_emit_menu_fourth(text, depth, menu->left_78, menu->flags_80, menu->flags_7C, scale, amount);

    menu_draw_eight_digit_number((f32)(x + 0x8B), (f32)text_y, depth, ship_stats_value_1a_capped_99(party, selection), 0xFF201008, 0);
    menu_draw_eight_digit_number((f32)(x + 0x10D), (f32)text_y, depth, ship_stats_value_18_capped_99(party, selection), 0xFF201008, 0);

    saved = text_style_get_depth();
    text_style_set_depth(depth);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_queue_at_position((s16)text_x, (s16)(y + 6), ship_status_draw_panel_text);
    menu_draw_eight_digit_number((f32)(x + 0xE3), (f32)(y + 0xB), depth, record->value_20, 0xFF201008, 0);

    text = sprite_file_find_group(field_menu_sprites3, 0x56);
    text->x_14 = (f32)(x + 0xFB);
    text->y_18 = (f32)(y + 0xA);
    scale = menu->depth_3C;
    amount = menu->width_8C + menu->extra_90;
    sprite_group_emit_menu_fourth(text, depth, menu->left_78, menu->flags_80, menu->flags_7C, scale, amount);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
