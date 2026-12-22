typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ThreeSlotPageInputOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} ThreeSlotPageInputOwner;

typedef struct ThreeSlotPageInputNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPageInputNode;

typedef struct ThreeSlotPageInputGlobal {
    u8 pad_00[0x10];
    ThreeSlotPageInputNode *entries[0x100];
} ThreeSlotPageInputGlobal;

extern ThreeSlotPageInputGlobal menu_screen_table;
extern u8 menu_page_records[];
extern s8 game_progress[];
extern ThreeSlotPageInputOwner *field_menu_root;
extern void *menu_pad_index;

extern void field_menu_set_status_panel_selection(s8 value);
extern void *item_description_text(s16 value);
extern void field_menu_set_help_text(void *value);
extern void three_slot_page_member_window_transition(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_resolve_resource_slot(int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

int three_slot_page_input(void)
{
    u8 *state;
    int selected;
    s32 index;
    u8 *ui_record;
    u8 *record;
    s32 value;

    state = field_menu_root->slot_24[0];
    selected = game_progress[*(u32 *)(menu_page_records + 0x7C) + 0x328];
    field_menu_set_status_panel_selection(selected);

    record = (u8 *)game_progress + selected * 0x5C;
    switch (*(s32 *)(state + 4)) {
    case 0:
        value = *(s16 *)(record + 0x10);
        break;
    case 1:
        value = *(s16 *)(record + 0x12);
        break;
    case 2:
        value = *(s16 *)(record + 0x14);
        break;
    }
    if (value != -1) {
        field_menu_set_help_text(item_description_text((s16)value));
    } else {
        field_menu_set_help_text(0);
    }

    switch (*(s32 *)(state + 0x6C)) {
    case 6:
        three_slot_page_member_window_transition();
        break;
    default:
        if (menu_input_fires(menu_pad_index, 5) != 0) {
            *(s32 *)(state + 8) = *(s32 *)(state + 4);
            *(s32 *)(state + 4) += 1;
            if (*(s32 *)(state + 4) >= 3) {
                *(s32 *)(state + 4) = 0;
            }
        } else if (menu_input_fires(menu_pad_index, 4) != 0) {
            *(s32 *)(state + 8) = *(s32 *)(state + 4);
            *(s32 *)(state + 4) -= 1;
            if (*(s32 *)(state + 4) < 0) {
                *(s32 *)(state + 4) = 2;
            }
        } else {
            if (menu_input_fires(menu_pad_index, 2) != 0) {
                field_menu_resolve_resource_slot(2);
                return 1;
            }
            if (menu_input_fires(menu_pad_index, 1) != 0) {
                field_menu_resolve_resource_slot(5);
                return -1;
            }
            if (menu_input_fires(menu_pad_index, 0x11) != 0) {
                *(s32 *)(state + 0x28) = *(s32 *)(state + 0x24);
                *(s32 *)(state + 0x24) = menu_mask_next_enabled(*(u32 *)(state + 0x2C), -1, *(s32 *)(state + 0x24), 0, 7);
            } else if (menu_input_fires(menu_pad_index, 0x10) != 0) {
                *(s32 *)(state + 0x28) = *(s32 *)(state + 0x24);
                *(s32 *)(state + 0x24) = menu_mask_next_enabled(*(u32 *)(state + 0x2C), 1, *(s32 *)(state + 0x24), 0, 7);
            } else {
                break;
            }
            goto set_companion;
        }
        index = *(s32 *)(state + 4) + 0x5A;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x15, 0);
        field_menu_resolve_resource_slot(4);
        index = *(s32 *)(state + 8) + 0x5A;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x14, 0);
        break;
    set_companion:
        *(s32 *)(state + 0x6C) = 6;
        break;
    }
    return 0;
}
