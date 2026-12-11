typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CrewStatPanelDrawSecondPanel {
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
} CrewStatPanelDrawSecondPanel;

typedef struct CrewStatPanelDrawSecondValues {
    u8 pad_00[0x4];
    s16 first_04;
    s16 second_06;
    s16 fourth_08;
    u8 pad_0A[0x10];
    s16 third_1A;
} CrewStatPanelDrawSecondValues;

typedef struct CrewStatPanelDrawSecondState {
    u8 pad_00[0x8];
    CrewStatPanelDrawSecondValues *values_08;
} CrewStatPanelDrawSecondState;

typedef struct CrewStatPanelDrawSecondResource {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} CrewStatPanelDrawSecondResource;

extern CrewStatPanelDrawSecondState menu_screen_table;
extern void *field_menu_sprites3;
extern const f32 lbl_8034B440;
extern const f32 lbl_8034B444;

extern CrewStatPanelDrawSecondResource *sprite_file_find_group(void *pool, s32 index);
extern void sprite_group_emit_menu_fourth(CrewStatPanelDrawSecondResource *resource, f32 depth, f32 scale, void *arg0, void *arg1,
                        f32 factor, f32 amount);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 flag);

void crew_stat_panel_draw_second(CrewStatPanelDrawSecondPanel *panel) {
    CrewStatPanelDrawSecondValues *values;
    CrewStatPanelDrawSecondResource *resource;
    s16 x;
    s16 y;
    f32 depth;
    f32 amount;
    f32 scale;

    values = menu_screen_table.values_08;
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

    menu_draw_eight_digit_number(x + 139, y + 10, depth, values->first_04, 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 269, y + 10, depth, values->second_06, 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 139, y + 34, depth, values->third_1A, 0xFF201008, 0);
    menu_draw_eight_digit_number(x + 269, y + 34, depth, values->fourth_08, 0xFF201008, 0);
}
