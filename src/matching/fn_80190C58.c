typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CrewStatPanelDrawShipPartPreviewPanel {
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
} CrewStatPanelDrawShipPartPreviewPanel;

typedef struct CrewStatPanelDrawShipPartPreviewValues {
    u8 pad_00[0x4];
    s16 first_04;
    s16 second_06;
    s16 fourth_08;
    u8 pad_0A[0x10];
    s16 third_1A;
} CrewStatPanelDrawShipPartPreviewValues;

typedef struct CrewStatPanelDrawShipPartPreviewStats {
    s16 first;
    s16 second;
    s16 fourth;
    s16 third;
} CrewStatPanelDrawShipPartPreviewStats;

typedef struct CrewStatPanelDrawShipPartPreviewSlots {
    u8 pad_00[0x22];
    s16 slots_22[1];
} CrewStatPanelDrawShipPartPreviewSlots;

typedef struct CrewStatPanelDrawShipPartPreviewState {
    u8 pad_00[0x4];
    CrewStatPanelDrawShipPartPreviewSlots *slots_04;
    CrewStatPanelDrawShipPartPreviewValues *values_08;
} CrewStatPanelDrawShipPartPreviewState;

typedef struct CrewStatPanelDrawShipPartPreviewConfig {
    u8 pad_000[0x52C];
    s32 slot_52C;
} CrewStatPanelDrawShipPartPreviewConfig;

typedef struct CrewStatPanelDrawShipPartPreviewResource {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} CrewStatPanelDrawShipPartPreviewResource;

extern CrewStatPanelDrawShipPartPreviewState menu_screen_table;
extern u8 menu_page_records[];
extern void *field_menu_sprites3;
extern const f32 lbl_8034B440;
extern const f32 lbl_8034B444;
extern char crew_stat_panel_draw_ship_part_preview_text[2];

extern s32 equipment_page_selected_id(void);
extern void field_menu_recompute_ship_stats(void);
extern u32 field_menu_stat_comparison_colour(s32 value, s32 previous);
extern CrewStatPanelDrawShipPartPreviewResource *sprite_file_find_group(void *pool, s32 index);
extern void sprite_group_emit_menu_fourth(CrewStatPanelDrawShipPartPreviewResource *resource, f32 depth, f32 scale, void *arg0, void *arg1,
                        f32 factor, f32 amount);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 flag);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 amount);

void crew_stat_panel_draw_ship_part_preview(CrewStatPanelDrawShipPartPreviewPanel *panel)
{
    CrewStatPanelDrawShipPartPreviewSlots *slots;
    CrewStatPanelDrawShipPartPreviewValues *values;
    s16 previous;
    CrewStatPanelDrawShipPartPreviewConfig *config;
    CrewStatPanelDrawShipPartPreviewStats old;
    CrewStatPanelDrawShipPartPreviewResource *resource;
    s32 selected;
    s16 x;
    s16 y;
    f32 amount;
    f32 scale;
    f32 saved;
    f32 depth;
    u32 color;

    config = (CrewStatPanelDrawShipPartPreviewConfig *)menu_page_records;
    slots = menu_screen_table.slots_04;
    values = menu_screen_table.values_08;
    selected = equipment_page_selected_id();
    old.first = values->first_04;
    old.second = values->second_06;
    old.fourth = values->fourth_08;
    old.third = values->third_1A;
    previous = slots->slots_22[config->slot_52C];
    if (selected == previous) {
        slots->slots_22[config->slot_52C] = -1;
    } else {
        slots->slots_22[config->slot_52C] = selected;
    }
    field_menu_recompute_ship_stats();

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
    color = field_menu_stat_comparison_colour(values->first_04, old.first);
    if (color != 0xFF201008) {
        menu_draw_eight_digit_number(x + 139, y + 10, depth, values->first_04, color, 0);
    } else {
        text_queue_at_position((f32)(x + 139), (f32)(y + 10), crew_stat_panel_draw_ship_part_preview_text);
    }
    color = field_menu_stat_comparison_colour(values->second_06, old.second);
    if (color != 0xFF201008) {
        menu_draw_eight_digit_number(x + 269, y + 10, depth, values->second_06, color, 0);
    } else {
        text_queue_at_position((f32)(x + 269), (f32)(y + 10), crew_stat_panel_draw_ship_part_preview_text);
    }
    color = field_menu_stat_comparison_colour(values->third_1A, old.third);
    if (color != 0xFF201008) {
        menu_draw_eight_digit_number(x + 139, y + 34, depth, values->third_1A, color, 0);
    } else {
        text_queue_at_position((f32)(x + 139), (f32)(y + 34), crew_stat_panel_draw_ship_part_preview_text);
    }
    color = field_menu_stat_comparison_colour(values->fourth_08, old.fourth);
    if (color != 0xFF201008) {
        menu_draw_eight_digit_number(x + 269, y + 34, depth, values->fourth_08, color, 0);
    } else {
        text_queue_at_position((f32)(x + 269), (f32)(y + 34), crew_stat_panel_draw_ship_part_preview_text);
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
    slots->slots_22[config->slot_52C] = previous;
    field_menu_recompute_ship_stats();
}
