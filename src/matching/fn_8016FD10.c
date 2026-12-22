typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CharacterScreenInputStepNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CharacterScreenInputStepNode;

/* menu_screen_table: screen globals; node table at 0x10. */
typedef struct CharacterScreenInputStepGlobal {
    u8 pad_00[0x10];
    CharacterScreenInputStepNode *entries[0x100];
} CharacterScreenInputStepGlobal;

typedef struct CharacterScreenInputStepState {
    u32 unused_00;
    int selected_04;
    int previous_08;
    u32 selected_mask_0C;
    u8 pad_10[0x14];
    int character_24;
    int previous_character_28;
    u32 character_mask_2C;
    u8 pad_30[0x14];
    int category_44;
    int previous_category_48;
    u32 category_mask_4C;
    u8 pad_50[0x1C];
    int phase_6C;
} CharacterScreenInputStepState;

extern CharacterScreenInputStepGlobal menu_screen_table;
extern u8 *field_menu_root;
extern void *menu_pad_index;
extern s8 game_progress[];
extern const f32 lbl_8034ADA4;
extern const f32 lbl_8034ADA8;
extern const f32 lbl_8034ADAC;
extern const f32 lbl_8034ADB0;

extern void character_screen_switch_character(void);
extern void panel_record_finish_animation(void *record);
extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, s16 animation, s16 selector);
extern int field_menu_feature_always_on(void);
extern int menu_input_fires(void *manager, int input);
extern u32 menu_mask_next_enabled(u32 mask, int direction, int current, int minimum, int maximum);
extern void field_menu_resolve_resource_slot(int sound);

/* Menu input step: moves the cursor, the category tab (showing the new
   category's rows and hiding the old one's) or the character, and returns
   1 on confirm, -1 on cancel, 0 otherwise. */
int character_screen_input_step(void)
{
    CharacterScreenInputStepState *state = *(CharacterScreenInputStepState **)(*(u8 **)(field_menu_root + 0x24));
    int index;
    u8 *record;
    int hide2;
    int hide1;
    int hide0;
    int show2;
    int show1;
    int show0;

    switch (state->phase_6C) {
    case 6:
        character_screen_switch_character();
        break;
    default:
        if (menu_input_fires(menu_pad_index, 5)) {
            state->previous_08 = state->selected_04;
            state->selected_04 = menu_mask_next_enabled(state->selected_mask_0C, 1, state->selected_04, 0, 7);
            goto selection_changed;
        } else if (menu_input_fires(menu_pad_index, 4)) {
            state->previous_08 = state->selected_04;
            state->selected_04 = menu_mask_next_enabled(state->selected_mask_0C, -1, state->selected_04, 0, 7);
            goto selection_changed;
        } else if (menu_input_fires(menu_pad_index, 7)) {
            state->previous_category_48 = state->category_44;
            state->category_44 = menu_mask_next_enabled(state->category_mask_4C, 1, state->category_44, 0, 7);
            goto category_changed;
        } else if (menu_input_fires(menu_pad_index, 6)) {
            state->previous_category_48 = state->category_44;
            state->category_44 = menu_mask_next_enabled(state->category_mask_4C, -1, state->category_44, 0, 7);
            goto category_changed;
        } else if (menu_input_fires(menu_pad_index, 2)) {
            field_menu_resolve_resource_slot(2);
            return 1;
        } else if (menu_input_fires(menu_pad_index, 1)) {
            field_menu_resolve_resource_slot(5);
            return -1;
        } else if (menu_input_fires(menu_pad_index, 0x11)) {
            state->previous_character_28 = state->character_24;
            state->character_24 = menu_mask_next_enabled(state->character_mask_2C, -1, state->character_24, 0, 7);
            goto character_changed;
        } else if (menu_input_fires(menu_pad_index, 0x10)) {
            state->previous_character_28 = state->character_24;
            state->character_24 = menu_mask_next_enabled(state->character_mask_2C, 1, state->character_24, 0, 7);
            goto character_changed;
        }
        break;

    selection_changed:
        index = state->selected_04 + 0x1F;
        panel_record_set_animation_state(menu_screen_table.entries[index]->payload_24 + 8, 0x15, 0);
        field_menu_resolve_resource_slot(4);
        index = state->previous_08 + 0x1F;
        panel_record_set_animation_state(menu_screen_table.entries[index]->payload_24 + 8, 0x14, 0);
        field_menu_resolve_resource_slot(-1);
        break;

    category_changed:
        /* Slide the new category's rows in (rows 61 + 64 * n; the last row of
           categories 0 and 1 sits at the footer position). */
        switch (state->category_44) {
        case 0:
            for (show0 = 0; show0 < 4; show0++) {
                index = show0 + 0x23;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                if (show0 == 3) {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, lbl_8034ADA8);
                } else {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, (f32)(show0 * 64 + 61));
                }
                panel_record_set_animation_state(record, 5, 0);
            }
            if (game_progress[state->character_24 + 0x328] == 0 && field_menu_feature_always_on() != 0) {
                record = menu_screen_table.entries[0x32]->payload_24 + 8;
                panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, lbl_8034ADAC);
                panel_record_set_animation_state(record, 5, 0);
            }
            break;
        case 1:
            for (show1 = 0; show1 < 5; show1++) {
                index = show1 + 0x27;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                if (show1 == 4) {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, lbl_8034ADA8);
                } else {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, (f32)(show1 * 64 + 61));
                }
                panel_record_set_animation_state(record, 5, 0);
            }
            break;
        case 2:
            for (show2 = 0; show2 < 6; show2++) {
                index = show2 + 0x2C;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                panel_record_start_two_axis(record, 6, -1, lbl_8034ADA4, (f32)(show2 * 64 + 61));
                panel_record_set_animation_state(record, 5, 0);
            }
            break;
        }

        /* Slide the previous category's rows out. */
        switch (state->previous_category_48) {
        case 0:
            for (hide0 = 0; hide0 < 4; hide0++) {
                index = hide0 + 0x23;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                if (hide0 == 3) {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, lbl_8034ADA8);
                } else {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, (f32)(hide0 * 64 + 61));
                }
                panel_record_set_animation_state(record, 10, 0);
            }
            if (game_progress[state->character_24 + 0x328] == 0 && field_menu_feature_always_on() != 0) {
                record = menu_screen_table.entries[0x32]->payload_24 + 8;
                panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, lbl_8034ADAC);
                panel_record_set_animation_state(record, 10, 0);
            }
            break;
        case 1:
            for (hide1 = 0; hide1 < 5; hide1++) {
                index = hide1 + 0x27;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                if (hide1 == 4) {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, lbl_8034ADA8);
                } else {
                    panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, (f32)(hide1 * 64 + 61));
                }
                panel_record_set_animation_state(record, 10, 0);
            }
            break;
        case 2:
            for (hide2 = 0; hide2 < 6; hide2++) {
                index = hide2 + 0x2C;
                record = menu_screen_table.entries[index]->payload_24 + 8;
                panel_record_finish_animation(record);
                panel_record_start_two_axis(record, 6, -1, lbl_8034ADB0, (f32)(hide2 * 64 + 61));
                panel_record_set_animation_state(record, 10, 0);
            }
            break;
        }
        field_menu_resolve_resource_slot(4);
        break;

    character_changed:
        state->phase_6C = 6;
        break;
    }
    return 0;
}
