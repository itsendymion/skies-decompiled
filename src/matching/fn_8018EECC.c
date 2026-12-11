typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CrewStatPanelDrawPanel {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x8];
    f32 scale_3C;
    u8 pad_40[0x34];
    f32 layer_74;
    f32 depth_78;
    void *arg_7C;
    void *arg_80;
    u8 pad_84[0x8];
    f32 offset_8C;
    f32 amount_90;
    u8 pad_94[0x28];
    struct CrewStatPanelDrawOwner *owner_BC;
} CrewStatPanelDrawPanel;

typedef struct CrewStatPanelDrawOwner {
    u8 pad_00[0x8];
    void *table_08;
} CrewStatPanelDrawOwner;

typedef struct CrewStatPanelDrawResource {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} CrewStatPanelDrawResource;

extern void *field_menu_sprites3;
extern const f32 lbl_8034B440;
extern const f32 lbl_8034B444;

extern CrewStatPanelDrawResource *sprite_file_find_group(void *pool, s32 index);
extern void sprite_group_emit_menu_fourth(CrewStatPanelDrawResource *resource, f32 depth, f32 scale, void *arg0, void *arg1,
                        f32 factor, f32 amount);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 flag);
extern s32 field_menu_crew_member_value(void *table, s32 index);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 depth);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(int amount);

void crew_stat_panel_draw(CrewStatPanelDrawPanel *panel) {
    void *table;
    CrewStatPanelDrawResource *resource;
    s16 x;
    s16 y;
    f32 depth;
    f32 amount;
    f32 scale;
    f32 saved;

    table = panel->owner_BC->table_08;
    x = (s16)panel->x_2C;
    y = (s16)panel->y_30;
    depth = lbl_8034B440 + (lbl_8034B444 + panel->layer_74);

    resource = sprite_file_find_group(field_menu_sprites3, 0x11);
    resource->x_14 = x + 28;
    resource->y_18 = y + 6;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x13);
    resource->x_14 = x + 160;
    resource->y_18 = y + 6;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x15);
    resource->x_14 = x + 28;
    resource->y_18 = y + 30;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x16);
    resource->x_14 = x + 160;
    resource->y_18 = y + 30;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x1E);
    resource->x_14 = x + 52;
    resource->y_18 = y + 10;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x20);
    resource->x_14 = x + 184;
    resource->y_18 = y + 10;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x22);
    resource->x_14 = x + 52;
    resource->y_18 = y + 34;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);
    resource = sprite_file_find_group(field_menu_sprites3, 0x23);
    resource->x_14 = x + 184;
    resource->y_18 = y + 34;
    scale = panel->scale_3C;
    amount = panel->offset_8C + panel->amount_90;
    sprite_group_emit_menu_fourth(resource, depth, panel->depth_78, panel->arg_80, panel->arg_7C, scale, amount);

    saved = text_style_get_depth();
    text_style_set_depth(depth);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    menu_draw_eight_digit_number(x + 139, y + 10, depth, field_menu_crew_member_value(table, 2), 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 269, y + 10, depth, field_menu_crew_member_value(table, 3), 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 139, y + 34, depth, field_menu_crew_member_value(table, 6), 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 269, y + 34, depth, field_menu_crew_member_value(table, 4), 0xFF201008, 0);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
