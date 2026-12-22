typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CrewStatPanelDrawPartPreviewPanel {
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
} CrewStatPanelDrawPartPreviewPanel;

typedef struct CrewStatPanelDrawPartPreviewValues {
    u8 pad_00[0x4];
    s16 first_04;
    s16 second_06;
    s16 fourth_08;
    u8 pad_0A[0x10];
    s16 third_1A;
} CrewStatPanelDrawPartPreviewValues;

typedef struct CrewStatPanelDrawPartPreviewSlots {
    s32 active;
    s32 preview;
} CrewStatPanelDrawPartPreviewSlots;

typedef struct CrewStatPanelDrawPartPreviewSnapshot {
    s16 first;
    s16 second;
    s16 fourth;
    s16 third;
} CrewStatPanelDrawPartPreviewSnapshot;

typedef struct CrewStatPanelDrawPartPreviewEntry {
    u8 pad_00[0x10];
    s32 slot_10;
} CrewStatPanelDrawPartPreviewEntry;

typedef struct CrewStatPanelDrawPartPreviewEntryData {
    u8 pad_00[0xBC];
    CrewStatPanelDrawPartPreviewEntry *entry_BC;
} CrewStatPanelDrawPartPreviewEntryData;

typedef struct CrewStatPanelDrawPartPreviewWindow {
    u8 pad_00[0x24];
    CrewStatPanelDrawPartPreviewEntryData *data_24;
} CrewStatPanelDrawPartPreviewWindow;

typedef struct CrewStatPanelDrawPartPreviewState {
    u8 pad_000[0x8];
    CrewStatPanelDrawPartPreviewValues *values_08;
    u8 pad_00C[0x218];
    CrewStatPanelDrawPartPreviewWindow *windows_224[1];
} CrewStatPanelDrawPartPreviewState;

typedef struct CrewStatPanelDrawPartPreviewConfig {
    u8 pad_000[0x61C];
    s32 member_61C;
    u8 pad_620[0x74];
    s32 window_694;
} CrewStatPanelDrawPartPreviewConfig;

typedef struct CrewStatPanelDrawPartPreviewResource {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} CrewStatPanelDrawPartPreviewResource;

extern CrewStatPanelDrawPartPreviewState menu_screen_table;
extern CrewStatPanelDrawPartPreviewConfig menu_page_records;
extern void *field_menu_sprites3;
extern const f32 lbl_8034B440;
extern const f32 lbl_8034B444;
extern char crew_stat_panel_draw_ship_part_preview_text[2];

extern s32 crew_role_shown_member(s32 member);
extern void flag_425_clear(s32 slot);
extern void flag_425_set(s32 slot);
extern void field_menu_recompute_ship_stats(void);
extern CrewStatPanelDrawPartPreviewResource *sprite_file_find_group(void *pool, s32 index);
extern void sprite_group_emit_menu_fourth(CrewStatPanelDrawPartPreviewResource *resource, f32 depth, f32 scale, void *arg0, void *arg1,
                        f32 factor, f32 amount);
extern u32 field_menu_stat_comparison_colour(s16 value, s16 base);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 flag);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_queue_at_position(s32 x, s32 y, char *text);

static inline s32 member_active_slot(void)
{
    return crew_role_shown_member(menu_page_records.member_61C);
}

static inline void draw_value(s16 *value, s16 base, f32 x, f32 y, f32 depth)
{
    u32 color = field_menu_stat_comparison_colour(*value, base);

    if (color != 0xFF201008) {
        menu_draw_eight_digit_number(x, y, depth, *value, color, 0);
    } else {
        text_queue_at_position((s32)x, (s32)y, crew_stat_panel_draw_ship_part_preview_text);
    }
}

void crew_stat_panel_draw_part_preview(CrewStatPanelDrawPartPreviewPanel *panel)
{
    s16 x;
    s16 y;
    CrewStatPanelDrawPartPreviewValues *values;
    CrewStatPanelDrawPartPreviewSlots slots;
    CrewStatPanelDrawPartPreviewSnapshot old;
    f32 saved;
    CrewStatPanelDrawPartPreviewResource *resource;
    f32 depth;
    f32 amount;
    f32 scale;

    values = menu_screen_table.values_08;
    slots.preview = menu_screen_table.windows_224[menu_page_records.window_694]->data_24->entry_BC->slot_10;
    slots.active = member_active_slot();
    old.first = values->first_04;
    old.second = values->second_06;
    old.fourth = values->fourth_08;
    old.third = values->third_1A;
    flag_425_clear(slots.active);
    flag_425_set(slots.preview);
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
    draw_value(&values->first_04, old.first, x + 139, y + 10, depth);
    draw_value(&values->second_06, old.second, x + 269, y + 10, depth);
    draw_value(&values->third_1A, old.third, x + 139, y + 34, depth);
    draw_value(&values->fourth_08, old.fourth, x + 269, y + 34, depth);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
    flag_425_clear(slots.preview);
    flag_425_set(slots.active);
    field_menu_recompute_ship_stats();
}
