typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardScreenInputStepOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} CardScreenInputStepOwner;

typedef struct CardScreenInputStepNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CardScreenInputStepNode;

typedef struct CardScreenInputStepGlobal {
    u8 pad_00[0x10];
    CardScreenInputStepNode *entries[0x100];
} CardScreenInputStepGlobal;

extern CardScreenInputStepGlobal menu_screen_table;
extern CardScreenInputStepOwner *field_menu_root;
extern void *menu_pad_index;

extern void *crew_member_description(s8 value);
extern void field_menu_set_help_text(void *value);
extern void member_window_page_task(void);
extern int menu_input_fires(void *manager, int value);
extern int flag_425_test(s8 value);
extern void field_menu_resolve_resource_slot(int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

int card_screen_input_step(void)
{
    u8 *state;
    s32 index;
    u8 *ui_record;
    u8 *record;

    state = field_menu_root->slot_24[0];
    record = *(u8 **)(menu_screen_table.entries[(s8)*(s32 *)(state + 4) + 0x85]->payload_24 + 0xBC);
    field_menu_set_help_text(crew_member_description((s8)*(s32 *)(record + 0x10)));

    switch (*(s32 *)(state + 0x6C)) {
    case 6:
        member_window_page_task();
        break;
    default:
        if (menu_input_fires(menu_pad_index, 5) != 0) {
            *(s32 *)(state + 8) = *(s32 *)(state + 4);
            *(s32 *)(state + 4) = menu_mask_next_enabled(*(u32 *)(state + 0xC), 1, *(s32 *)(state + 4), 0, 0x18);
            if (*(s32 *)(state + 4) != *(s32 *)(state + 8)) {
                goto redraw;
            }
            break;
        } else if (menu_input_fires(menu_pad_index, 4) != 0) {
            *(s32 *)(state + 8) = *(s32 *)(state + 4);
            *(s32 *)(state + 4) = menu_mask_next_enabled(*(u32 *)(state + 0xC), -1, *(s32 *)(state + 4), 0, 0x18);
            if (*(s32 *)(state + 4) != *(s32 *)(state + 8)) {
                goto redraw;
            }
            break;
        } else {
            if (menu_input_fires(menu_pad_index, 2) != 0) {
                record = *(u8 **)(menu_screen_table.entries[*(s32 *)(state + 4) + 0x85]->payload_24 + 0xBC);
                if (flag_425_test((s8)*(s32 *)(record + 0x10)) != 0) {
                    break;
                }
                field_menu_resolve_resource_slot(2);
                return 1;
            }
            if (menu_input_fires(menu_pad_index, 1) != 0) {
                field_menu_resolve_resource_slot(5);
                return -1;
            }
            if (menu_input_fires(menu_pad_index, 0x11) != 0) {
                *(s32 *)(state + 0x48) = *(s32 *)(state + 0x44);
                *(s32 *)(state + 0x44) = menu_mask_next_enabled(*(u32 *)(state + 0x4C), -1, *(s32 *)(state + 0x44), 0, 0x18);
            } else if (menu_input_fires(menu_pad_index, 0x10) != 0) {
                *(s32 *)(state + 0x48) = *(s32 *)(state + 0x44);
                *(s32 *)(state + 0x44) = menu_mask_next_enabled(*(u32 *)(state + 0x4C), 1, *(s32 *)(state + 0x44), 0, 0x18);
            } else {
                break;
            }
            goto set_companion;
        }
    redraw:
        index = *(s32 *)(state + 4) + 0x83;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x15, 0);
        field_menu_resolve_resource_slot(4);
        index = *(s32 *)(state + 4) + 0x85;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x15, 0);
        index = *(s32 *)(state + 8) + 0x83;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x14, 0);
        index = *(s32 *)(state + 8) + 0x85;
        ui_record = menu_screen_table.entries[index]->payload_24 + 8;
        panel_record_set_animation_state(ui_record, 0x14, 0);
        break;
    set_companion:
        *(s32 *)(state + 0x6C) = 6;
        break;
    }
    return 0;
}
