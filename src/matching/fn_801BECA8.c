typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopScreenFourChoiceMenuResource {
    u8 pad_00[0x40];
    u8 active_40;
} ShopScreenFourChoiceMenuResource;

typedef struct ShopScreenFourChoiceMenuResourceWrap {
    u8 pad_00[0x28];
    ShopScreenFourChoiceMenuResource *resource_28;
} ShopScreenFourChoiceMenuResourceWrap;

typedef struct ShopScreenFourChoiceMenuData {
    u8 field_00;
    u8 selection_01;
    u8 state_02;
    u8 field_03;
    u8 pad_04[0x1F4];
    ShopScreenFourChoiceMenuResourceWrap *resource_1F8;
    ShopScreenFourChoiceMenuResourceWrap *resource_1FC;
    u32 field_200;
    ShopScreenFourChoiceMenuResourceWrap *resource_204;
    ShopScreenFourChoiceMenuResourceWrap *resource_208;
    ShopScreenFourChoiceMenuResourceWrap *resource_20C;
    ShopScreenFourChoiceMenuResourceWrap *resource_210;
} ShopScreenFourChoiceMenuData;

typedef struct ShopScreenFourChoiceMenuOwner {
    u8 pad_00[0x19];
    u8 outer_state_19;
    u8 pad_1A[0x0A];
    ShopScreenFourChoiceMenuData *data_24;
} ShopScreenFourChoiceMenuOwner;

typedef struct ShopScreenFourChoiceMenuInput {
    u32 buttons_00;
    u32 field_04;
    u32 buttons_08;
} ShopScreenFourChoiceMenuInput;

extern const f32 lbl_8034BB88;
extern const f32 lbl_8034BB8C;
extern const f32 lbl_8034BB90;
extern const f32 lbl_8034BB94;
extern const f32 lbl_8034BB98;
extern const f32 lbl_8034BB9C;
extern const f32 lbl_8034BBA0;
extern ShopScreenFourChoiceMenuInput *pad_record_table[];

extern void panel_record_set_animation_state(ShopScreenFourChoiceMenuResource *resource, s32 command,
                        s32 subcode);
extern s32 panel_record_is_animating(ShopScreenFourChoiceMenuResource *resource);
extern void panel_record_start_transition(ShopScreenFourChoiceMenuResource *resource, s32 command, f32 value,
                        s32 subcode);
extern void panel_record_start_y_move(ShopScreenFourChoiceMenuResource *resource, s32 command, f32 value,
                        s32 subcode);
extern s32 menu_input_fires(s32 port, s32 button);
extern void menu_sound_play(s32 value);
extern void menu_sound_play_replacing(s32 value);
extern void shop_release_child_visuals(ShopScreenFourChoiceMenuOwner *owner);

#define RESOURCE(data, member) ((data)->member->resource_28)
#define data (owner->data_24)

void shop_screen_four_choice_menu(ShopScreenFourChoiceMenuOwner *owner)
{
    u16 command;

    switch (data->state_02) {
    case 0:
        panel_record_start_transition(RESOURCE(data, resource_1F8), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_1F8), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_1FC), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 2);
        panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 4);
        panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 6);
        panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 8);
        panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB88, 4);
        panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 10);
        data->state_02 = 1;
        break;

    case 1:
        if (panel_record_is_animating(RESOURCE(data, resource_210)) != 0) {
            goto case_1_waiting;
        }
case_1_ready:
        panel_record_set_animation_state(RESOURCE(data, resource_1F8), 20, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 20, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 21, 0);
        data->state_02 = 2;
        data->selection_01 = 0;
        break;
case_1_waiting:
        if ((pad_record_table[0]->buttons_08 & 0x100) == 0) {
            break;
        }
        shop_release_child_visuals(owner);
        goto case_1_ready;

    case 2:
        if (panel_record_is_animating(RESOURCE(data, resource_204)) == 0 &&
            panel_record_is_animating(RESOURCE(data, resource_208)) == 0 &&
            panel_record_is_animating(RESOURCE(data, resource_20C)) == 0 &&
            panel_record_is_animating(RESOURCE(data, resource_210)) == 0) {
            data->state_02 = 3;
            break;
        }
        if ((pad_record_table[0]->buttons_00 & 8) != 0 &&
            (pad_record_table[0]->buttons_00 & 4) != 0) {
            shop_release_child_visuals(owner);
            data->state_02 = 3;
        }
        break;

    case 3:
        if (menu_input_fires(0, 1) != 0) {
            data->state_02 = 10;
            menu_sound_play(5);
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            if (data->selection_01 == 0) {
                data->selection_01 = 4;
            }
            data->selection_01--;
            goto selection_changed;
        }
        if (menu_input_fires(0, 5) != 0) {
            data->selection_01++;
            if (data->selection_01 == 4) {
                data->selection_01 = 0;
            }
            goto selection_changed;
        }
        goto confirm_selection;

selection_changed:
        menu_sound_play(4);
        command = 20;
        if (data->selection_01 == 0) {
            command = 21;
        }
        panel_record_set_animation_state(RESOURCE(data, resource_204), command, 0);
        command = 20;
        if (data->selection_01 == 1) {
            command = 21;
        }
        panel_record_set_animation_state(RESOURCE(data, resource_208), command, 0);
        command = 20;
        if (data->selection_01 == 2) {
            command = 21;
        }
        panel_record_set_animation_state(RESOURCE(data, resource_20C), command, 0);
        command = 20;
        if (data->selection_01 == 3) {
            command = 21;
        }
        panel_record_set_animation_state(RESOURCE(data, resource_210), command, 0);
        break;

confirm_selection:
        if ((pad_record_table[0]->buttons_08 & 0x100) == 0) {
            break;
        }
        shop_release_child_visuals(owner);
        menu_sound_play_replacing(2);
        switch (data->selection_01) {
        case 0:
            panel_record_start_y_move(RESOURCE(data, resource_1FC), 6, lbl_8034BB8C, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
            panel_record_start_y_move(RESOURCE(data, resource_204), 6, lbl_8034BB90, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB94, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 1);
            panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
            data->field_03 = 0;
            data->state_02 = 4;
            break;
        case 1:
            panel_record_start_y_move(RESOURCE(data, resource_1FC), 6, lbl_8034BB8C, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
            panel_record_start_y_move(RESOURCE(data, resource_208), 6, lbl_8034BB90, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB94, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 1);
            panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
            data->field_03 = 0;
            data->state_02 = 6;
            break;
        case 2:
            panel_record_start_transition(RESOURCE(data, resource_1FC), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB94, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
            panel_record_start_y_move(RESOURCE(data, resource_20C), 6, lbl_8034BB90, -1);
            panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 1);
            panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB94, 4);
            panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
            data->field_03 = 0;
            data->state_02 = 8;
            break;
        case 3:
            data->state_02 = 10;
            break;
        }
        break;

    case 8:
        if (panel_record_is_animating(RESOURCE(data, resource_1FC)) == 0) {
            data->state_02 = 9;
            RESOURCE(data, resource_20C)->active_40 = 0;
            panel_record_set_animation_state(RESOURCE(data, resource_20C), 20, 0);
        }
        break;

    case 9:
        owner->outer_state_19 = 10;
        data->state_02 = 17;
        break;

    case 4:
        if (panel_record_is_animating(RESOURCE(data, resource_1FC)) == 0) {
            data->state_02 = 5;
            RESOURCE(data, resource_204)->active_40 = 0;
            panel_record_set_animation_state(RESOURCE(data, resource_204), 20, 0);
        }
        break;

    case 5:
        owner->outer_state_19 = 8;
        data->state_02 = 13;
        break;

    case 6:
        if (panel_record_is_animating(RESOURCE(data, resource_1FC)) == 0) {
            data->state_02 = 7;
            RESOURCE(data, resource_208)->active_40 = 0;
            panel_record_set_animation_state(RESOURCE(data, resource_208), 20, 0);
        }
        break;

    case 7:
        owner->outer_state_19 = 9;
        data->state_02 = 15;
        break;

    case 10:
        panel_record_set_animation_state(RESOURCE(data, resource_1F8), 21, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 21, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 20, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_208), 20, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 20, 0);
        panel_record_set_animation_state(RESOURCE(data, resource_210), 20, 0);
        data->state_02 = 11;
        break;

    case 11:
        if (panel_record_is_animating(RESOURCE(data, resource_1F8)) == 0) {
            panel_record_start_transition(RESOURCE(data, resource_1F8), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_1F8), 15, 0);
            panel_record_start_transition(RESOURCE(data, resource_1FC), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 2);
            panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 4);
            panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 6);
            panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 8);
            panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB94, 5);
            panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 10);
            data->state_02 = 12;
        } else if (menu_input_fires(0, 1) != 0) {
            shop_release_child_visuals(owner);
            data->state_02 = 12;
        }
        break;

    case 12:
        if (panel_record_is_animating(RESOURCE(data, resource_210)) == 0) {
            owner->outer_state_19 = 12;
        }
        break;

    case 17:
        RESOURCE(data, resource_20C)->active_40 = 1;
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 21, 0);
        data->state_02 = 18;
        /* fall through */
    case 18:
        if (panel_record_is_animating(RESOURCE(data, resource_20C)) != 0) {
            break;
        }
        panel_record_start_transition(RESOURCE(data, resource_1FC), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
        panel_record_start_y_move(RESOURCE(data, resource_20C), 6, lbl_8034BB98, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB88, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 1);
        panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
        data->state_02 = 19;
        break;

    case 13:
        RESOURCE(data, resource_204)->active_40 = 1;
        panel_record_set_animation_state(RESOURCE(data, resource_204), 21, 0);
        data->state_02 = 14;
        /* fall through */
    case 14:
        if (panel_record_is_animating(RESOURCE(data, resource_204)) != 0) {
            break;
        }
        panel_record_start_y_move(RESOURCE(data, resource_1FC), 6, lbl_8034BB90, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
        panel_record_start_y_move(RESOURCE(data, resource_204), 6, lbl_8034BB9C, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_208), 6, lbl_8034BB88, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 1);
        panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
        data->state_02 = 19;
        break;

    case 15:
        RESOURCE(data, resource_208)->active_40 = 1;
        panel_record_set_animation_state(RESOURCE(data, resource_208), 21, 0);
        data->state_02 = 16;
        /* fall through */
    case 16:
        if (panel_record_is_animating(RESOURCE(data, resource_208)) != 0) {
            break;
        }
        panel_record_start_y_move(RESOURCE(data, resource_1FC), 6, lbl_8034BB90, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_1FC), 15, 0);
        panel_record_start_y_move(RESOURCE(data, resource_208), 6, lbl_8034BBA0, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_208), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_204), 6, lbl_8034BB88, -1);
        panel_record_set_animation_state(RESOURCE(data, resource_204), 15, 0);
        panel_record_start_transition(RESOURCE(data, resource_20C), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_20C), 15, 1);
        panel_record_start_transition(RESOURCE(data, resource_210), 6, lbl_8034BB88, 5);
        panel_record_set_animation_state(RESOURCE(data, resource_210), 15, 2);
        data->state_02 = 19;
        break;

    case 19:
        if (menu_input_fires(0, 1) != 0) {
            shop_release_child_visuals(owner);
            data->state_02 = 3;
        } else if (panel_record_is_animating(RESOURCE(data, resource_208)) == 0) {
            data->state_02 = 3;
        }
        break;
    }
}

#undef data
