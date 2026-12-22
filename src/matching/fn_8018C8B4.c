typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct StatusPanelSevenSlotValuesSlot {
    char *text_00;
    s32 state_04;
} StatusPanelSevenSlotValuesSlot;

typedef struct StatusPanelSevenSlotValuesRecord {
    u8 kind_00;
    s8 level_01;
    s8 mode_02;
    u8 flag_03;
    u8 pad_04[4];
    StatusPanelSevenSlotValuesSlot slots_08[7];
} StatusPanelSevenSlotValuesRecord;

typedef struct StatusPanelSevenSlotValuesPanel {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 depth_74;
    f32 left_78;
    u32 flags_7C;
    u32 flags_80;
    u8 pad_84[0x38];
    StatusPanelSevenSlotValuesRecord *record_BC;
} StatusPanelSevenSlotValuesPanel;

typedef struct StatusPanelSevenSlotValuesSprite {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} StatusPanelSevenSlotValuesSprite;

extern s32 equipment_changes_shown;
extern void *field_menu_sprites3;
extern char status_panel_seven_slot_values_text[2]; /* "-" */

extern void status_panel_fill_member_record(StatusPanelSevenSlotValuesRecord *record, u8 flag, s8 level, s8 mode, u8 kind);
extern void status_panel_preview_equipment(StatusPanelSevenSlotValuesRecord *record);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 value);
extern StatusPanelSevenSlotValuesSprite *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_emit_menu_fourth(StatusPanelSevenSlotValuesSprite *sprite, f32 depth, f32 left, u32 flags_a, u32 flags_b, f32 scale,
                        f32 amount);
extern void text_queue_at_position(s16 x, s16 y, char *text);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, char *text, u32 color, s32 flag);

/* Draws the seven value slots of a record panel (status_panel_text_page record format): each slot is sprite 0x10 + i
 * with its text beside it, a dash for state 1, otherwise the text coloured by state (the colour carries over
 * for unknown states). Kind 2/3 records refresh their text first; kind 2 also clears pending (1) states. */
void status_panel_seven_slot_values(StatusPanelSevenSlotValuesPanel *panel)
{
    s16 x;
    s16 y;
    f32 depth;
    u32 color;
    StatusPanelSevenSlotValuesRecord *record;
    StatusPanelSevenSlotValuesSprite *sprite;

    record = panel->record_BC;
    status_panel_fill_member_record(record, record->flag_03, 0, 0, record->kind_00);
    switch ((s8)record->kind_00) {
    case 2:
        if (equipment_changes_shown == 1) {
            status_panel_preview_equipment(record);
            if (record->slots_08[0].state_04 == 1) {
                record->slots_08[0].state_04 = 0;
            }
            if (record->slots_08[1].state_04 == 1) {
                record->slots_08[1].state_04 = 0;
            }
            if (record->slots_08[2].state_04 == 1) {
                record->slots_08[2].state_04 = 0;
            }
            if (record->slots_08[3].state_04 == 1) {
                record->slots_08[3].state_04 = 0;
            }
            if (record->slots_08[4].state_04 == 1) {
                record->slots_08[4].state_04 = 0;
            }
            if (record->slots_08[5].state_04 == 1) {
                record->slots_08[5].state_04 = 0;
            }
            if (record->slots_08[6].state_04 == 1) {
                record->slots_08[6].state_04 = 0;
            }
        }
        break;
    case 3:
        status_panel_preview_equipment(record);
        break;
    }
    x = (s16)panel->x_2C;
    y = (s16)panel->y_30;
    depth = text_style_get_depth();
    text_style_set_depth(10.0f + panel->depth_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    color = 0xFF201008;
    sprite = sprite_file_find_group(field_menu_sprites3, 0x10);
    sprite->x_14 = x + 0x10;
    sprite->y_18 = y + 6;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[0].state_04 == 1) {
        text_queue_at_position(x + 0x3F, y + 10, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[0].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0x3F, y + 10, 10.0f + panel->depth_74, record->slots_08[0].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x11);
    sprite->x_14 = x + 0x58;
    sprite->y_18 = y + 6;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[1].state_04 == 1) {
        text_queue_at_position(x + 0x87, y + 10, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[1].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0x87, y + 10, 10.0f + panel->depth_74, record->slots_08[1].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x12);
    sprite->x_14 = x + 0xA0;
    sprite->y_18 = y + 6;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[2].state_04 == 1) {
        text_queue_at_position(x + 0xCF, y + 10, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[2].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0xCF, y + 10, 10.0f + panel->depth_74, record->slots_08[2].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x13);
    sprite->x_14 = x + 0xE8;
    sprite->y_18 = y + 6;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[3].state_04 == 1) {
        text_queue_at_position(x + 0x117, y + 10, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[3].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0x117, y + 10, 10.0f + panel->depth_74, record->slots_08[3].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x14);
    sprite->x_14 = x + 0x10;
    sprite->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[4].state_04 == 1) {
        text_queue_at_position(x + 0x3F, y + 0x22, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[4].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0x3F, y + 0x22, 10.0f + panel->depth_74, record->slots_08[4].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x15);
    sprite->x_14 = x + 0x58;
    sprite->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[5].state_04 == 1) {
        text_queue_at_position(x + 0x87, y + 0x22, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[5].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0x87, y + 0x22, 10.0f + panel->depth_74, record->slots_08[5].text_00, color, 0);
    }
    sprite = sprite_file_find_group(field_menu_sprites3, 0x16);
    sprite->x_14 = x + 0xA0;
    sprite->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(sprite, 10.0f + panel->depth_74, panel->left_78, panel->flags_80, panel->flags_7C,
                1.0f, 1.0f);
    if (record->slots_08[6].state_04 == 1) {
        text_queue_at_position(x + 0xCF, y + 0x22, status_panel_seven_slot_values_text);
    } else {
        switch (record->slots_08[6].state_04) {
        case 2:
            color = 0xFF2B5000;
            break;
        case 3:
            color = 0xFF800000;
            break;
        case 0:
            color = 0xFF201008;
            break;
        }
        menu_draw_eight_digit_number(x + 0xCF, y + 0x22, 10.0f + panel->depth_74, record->slots_08[6].text_00, color, 0);
    }
    text_colour_stack_pop(1);
    text_style_set_depth(depth);
}
