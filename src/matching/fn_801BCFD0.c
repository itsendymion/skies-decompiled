typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopWantedListChoiceAnim {
    char pad_00[0x1A];
    u16 field_1A;
    char pad_1C[0x0C];
    void *field_28;
    void *field_2C;
    void *field_30;
} ShopWantedListChoiceAnim;

typedef struct ShopWantedListChoiceVisual {
    char pad_00[0x56];
    s16 field_56;
} ShopWantedListChoiceVisual;

typedef struct ShopWantedListChoiceObject {
    char pad_00[0x24];
    u8 *field_24;
    ShopWantedListChoiceVisual *field_28;
    ShopWantedListChoiceAnim *field_2C;
    ShopWantedListChoiceAnim *field_30;
} ShopWantedListChoiceObject;

typedef struct ShopWantedListChoiceState {
    char pad_00[3];
    u8 mode_03;
    s16 choice_04;
    char pad_06[0x30];
    u8 field_36;
    char pad_37[0x1C1];
    ShopWantedListChoiceObject *object_1F8;
    char pad_1FC[8];
    ShopWantedListChoiceObject *object_204;
    ShopWantedListChoiceObject *object_208;
    ShopWantedListChoiceObject *object_20C;
    ShopWantedListChoiceObject *object_210;
    ShopWantedListChoiceObject *object_214;
    ShopWantedListChoiceObject *object_218;
} ShopWantedListChoiceState;

typedef struct ShopWantedListChoiceRoot {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x0A];
    ShopWantedListChoiceState *state_24;
} ShopWantedListChoiceRoot;

typedef struct ShopWantedListChoiceController {
    char pad_00[8];
    u32 flags_08;
} ShopWantedListChoiceController;

extern s32 reset_in_progress;
extern ShopWantedListChoiceController *pad_record_table[];
extern s8 script_byte_variables[];
extern char shop_wanted_list_choice_format[];
extern char wanted_poster_early_suffix;
extern char wanted_poster_full_suffix;
extern void *wanted_poster_picture;
extern const float lbl_8034BAF8;
extern const float lbl_8034BAFC;
extern const float lbl_8034BB00;
extern const float lbl_8034BB04;
extern const float lbl_8034BB08;
extern const float lbl_8034BB0C;
extern const float lbl_8034BB10;
extern const float lbl_8034BB14;
extern const float lbl_8034BB68;

extern ShopWantedListChoiceObject *shop_equipment_detail_window_create(ShopWantedListChoiceRoot *root, float arg1);
extern ShopWantedListChoiceObject *shop_wanted_list_window_create(ShopWantedListChoiceRoot *root, s32 arg1);
extern s32 menu_input_fires(s32 arg0, s32 arg1);
extern void shop_release_child_visuals(ShopWantedListChoiceRoot *root);
extern s32 panel_record_is_animating(ShopWantedListChoiceVisual *anim);
extern void panel_record_set_animation_state(ShopWantedListChoiceVisual *anim, s16 arg1, s16 arg2);
extern void panel_record_start_two_axis(ShopWantedListChoiceVisual *anim, s16 arg1, s16 arg2, float arg3, float arg4);
extern void panel_record_start_transition(ShopWantedListChoiceVisual *anim, s16 arg1, float arg2, s32 arg3);
extern void panel_record_start_y_move(ShopWantedListChoiceVisual *anim, s16 arg1, float arg2, s32 arg3);
extern void shop_release_child_task_slot(ShopWantedListChoiceRoot *root, s32 index);
extern void *model_load_with_textures(char *path);
extern void wanted_list_load_archive(void);
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);
extern void texture_cache_register_list(void *arg0);
extern void fn_8025CB24(char *dst, char *fmt, ...);
extern void fn_8025F0B0(char *dst, char *suffix);

void shop_wanted_list_choice(ShopWantedListChoiceRoot *root) {
    ShopWantedListChoiceObject *object;
    u16 choice;
    char path[0x20];

    if (reset_in_progress != 0) {
        root->state_24->mode_03 = 10;
    }

    switch (root->state_24->mode_03) {
    case 0:
        root->state_24->field_36 = 0;
        root->state_24->object_204->field_24[0] = 1;
        root->state_24->object_208->field_24[0] = 1;
        root->state_24->object_210->field_24[0] = 1;
        root->state_24->object_214 = shop_equipment_detail_window_create(root, lbl_8034BAF8);
        root->state_24->object_218 = shop_wanted_list_window_create(root, 1);
        panel_record_start_two_axis(root->state_24->object_214->field_28, 6, 4, lbl_8034BAFC, lbl_8034BB00);
        panel_record_set_animation_state(root->state_24->object_214->field_28, 15, 0);
        panel_record_start_transition(root->state_24->object_218->field_28, 6, lbl_8034BB04, -1);
        panel_record_set_animation_state(root->state_24->object_218->field_28, 15, 2);
        root->state_24->mode_03 = 2;
        root->state_24->object_218->field_30->field_1A = root->state_24->choice_04;
        root->state_24->object_214->field_28->field_56 = root->state_24->choice_04;
        break;
    case 2:
        object = root->state_24->object_218;
        if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
            root->state_24->mode_03 = 9;
            panel_record_start_two_axis(root->state_24->object_214->field_28, 6, 5, lbl_8034BB08, lbl_8034BB0C);
            panel_record_set_animation_state(root->state_24->object_214->field_28, 15, 0);
            panel_record_start_transition(root->state_24->object_218->field_28, 6, lbl_8034BB10, -1);
            panel_record_set_animation_state(root->state_24->object_218->field_28, 15, 0);
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            if (object->field_30->field_1A == 0) {
                object->field_30->field_1A = 7;
            } else {
                object->field_30->field_1A--;
            }
            sound_effect_play(2, 1, 4);
            break;
        }
        if (menu_input_fires(0, 5) != 0) {
            if (object->field_30->field_1A == 7) {
                object->field_30->field_1A = 0;
            } else {
                object->field_30->field_1A++;
            }
            sound_effect_play(2, 1, 4);
            break;
        }
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            if (script_byte_variables[(choice = object->field_30->field_1A) + 0x64] != 0) {
                root->state_24->choice_04 = choice;
                root->state_24->mode_03 = 11;
                panel_record_start_two_axis(root->state_24->object_214->field_28, 6, 5, lbl_8034BB08, lbl_8034BB0C);
                panel_record_set_animation_state(root->state_24->object_214->field_28, 15, 0);
                panel_record_start_transition(root->state_24->object_218->field_28, 6, lbl_8034BB10, -1);
                panel_record_set_animation_state(root->state_24->object_218->field_28, 15, 0);
                panel_record_start_transition(root->state_24->object_1F8->field_28, 6, lbl_8034BB14, 5);
                panel_record_set_animation_state(root->state_24->object_1F8->field_28, 15, 0);
                panel_record_set_animation_state(root->state_24->object_20C->field_28, 21, 0);
                panel_record_start_y_move(root->state_24->object_20C->field_28, 6, lbl_8034BB68, -1);
                panel_record_set_animation_state(root->state_24->object_20C->field_28, 15, 2);
            } else {
                sound_effect_play(0, 1, 3);
            }
        }
        break;
    case 9:
        if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 10;
        } else if (panel_record_is_animating(root->state_24->object_214->field_28) == 0) {
            root->state_24->mode_03 = 10;
        }
        break;
    case 10:
        shop_release_child_task_slot(root, 7);
        shop_release_child_task_slot(root, 8);
        root->state_24->object_204->field_24[0] = 0;
        root->state_24->object_208->field_24[0] = 0;
        root->state_24->object_210->field_24[0] = 0;
        root->state_24->choice_04 = 0;
        root->state_19 = 5;
        break;
    case 11:
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 12;
            panel_record_set_animation_state(root->state_24->object_20C->field_28, 20, 0);
        } else if (panel_record_is_animating(root->state_24->object_214->field_28) == 0) {
            root->state_24->mode_03 = 12;
            panel_record_set_animation_state(root->state_24->object_20C->field_28, 20, 0);
        }
        break;
    case 12:
        shop_release_child_task_slot(root, 7);
        shop_release_child_task_slot(root, 8);
        root->state_19 = 11;
        root->state_24->mode_03 = 0;
        fn_8025CB24(path, shop_wanted_list_choice_format, root->state_24->choice_04 + 1);
        if (script_byte_variables[root->state_24->choice_04 + 0x64] < 3) {
            fn_8025F0B0(path, &wanted_poster_early_suffix);
        } else {
            fn_8025F0B0(path, &wanted_poster_full_suffix);
        }
        wanted_poster_picture = model_load_with_textures(path);
        texture_cache_register_list(*(void **)((char *)(*(void **)((char *)wanted_poster_picture + 4)) + 0x20));
        wanted_list_load_archive();
        break;
    default:
        break;
    }
}
