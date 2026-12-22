typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801BC490Visual Fn801BC490Visual;

typedef struct ShopWantedPosterViewObject {
    char pad_00[0x28];
    Fn801BC490Visual *field_28;
} ShopWantedPosterViewObject;

typedef struct ShopWantedPosterViewState {
    char pad_00[3];
    u8 mode_03;
    s16 choice_04;
    char pad_06[0x30];
    u8 field_36;
    char pad_37[0x1C1];
    ShopWantedPosterViewObject *object_1F8;
    char pad_1FC[0x10];
    ShopWantedPosterViewObject *object_20C;
} ShopWantedPosterViewState;

typedef struct ShopWantedPosterViewRoot {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x0A];
    ShopWantedPosterViewState *state_24;
} ShopWantedPosterViewRoot;

typedef struct ShopWantedPosterViewController {
    char pad_00[8];
    u32 flags_08;
} ShopWantedPosterViewController;

typedef struct ShopWantedPosterViewLoaded {
    char pad_00[4];
    struct ShopWantedPosterViewLoadedInner *inner_04;
} ShopWantedPosterViewLoaded;

typedef struct ShopWantedPosterViewLoadedInner {
    char pad_00[0x20];
    void *handle_20;
} ShopWantedPosterViewLoadedInner;

extern s32 reset_in_progress;
extern ShopWantedPosterViewController *pad_record_table[];
extern s8 script_byte_variables[];
extern u32 event_flag_bits[];
extern char shop_wanted_list_choice_format[];
extern char wanted_poster_early_suffix;
extern char wanted_poster_full_suffix;
extern ShopWantedPosterViewLoaded *wanted_poster_picture;
extern s16 wanted_poster_y;
extern s16 wanted_poster_x;
extern const f32 lbl_8034BB18;
extern const f32 lbl_8034BB28;
extern const f32 lbl_8034BB2C;

extern void shop_draw_command_list_panel(s32 x, s32 y, f32 scale, s32 choice, s32 count);
extern void panel_record_set_animation_state(Fn801BC490Visual *visual, s16 arg1, s16 arg2);
extern void panel_record_start_transition(Fn801BC490Visual *visual, s16 arg1, f32 arg2, s32 arg3);
extern void panel_record_start_y_move(Fn801BC490Visual *visual, s16 arg1, f32 arg2, s32 arg3);
extern ShopWantedPosterViewLoaded *model_load_with_textures(char *path);
extern void arena_free_list0_clone(void *block);
extern void wanted_list_release_resources(void);
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);
extern void texture_cache_register_list(void *handle);
extern void texture_cache_release_list(void *handle, s32 arg1);
extern void fn_8025CB24(char *dst, char *fmt, ...);
extern void fn_8025F0B0(char *dst, char *suffix);

void shop_wanted_poster_view(ShopWantedPosterViewRoot *root)
{
    s32 count;
    s32 i;
    s16 x;
    s16 y;
    u32 slot;
    u32 buttons;
    char path[0x20];

    if (reset_in_progress != 0) {
        root->state_24->mode_03 = 10;
    }

    count = 0;
    for (i = 0; i < 8; i++) {
        if (script_byte_variables[0x64 + i] != 0) {
            count++;
        }
    }

    switch (root->state_24->mode_03) {
    case 0:
        root->state_24->field_36 = 0;
        root->state_24->mode_03 = 1;
        wanted_poster_x = 0x280;
        wanted_poster_y = -0x280;
        sound_effect_play(2, 1, 4);
        break;
    case 1:
        shop_draw_command_list_panel(wanted_poster_x, wanted_poster_y, lbl_8034BB28, root->state_24->choice_04, 0);
        wanted_poster_x -= 0x60;
        wanted_poster_y += 0x60;
        if (wanted_poster_x <= 0) {
            wanted_poster_x = 0;
        }
        if (wanted_poster_y >= 0) {
            wanted_poster_y = 0;
        }
        if (wanted_poster_x == 0 && wanted_poster_y == 0) {
            root->state_24->mode_03 = 2;
        }
        break;
    case 2:
        shop_draw_command_list_panel(0, 0, lbl_8034BB28, root->state_24->choice_04, count);
        slot = root->state_24->choice_04 + 0xAC8;
        event_flag_bits[slot >> 5] |= 1 << (slot & 0x1F);
        buttons = pad_record_table[0]->flags_08;
        if ((buttons & 0x40) && count > 1) {
            root->state_24->mode_03 = 3;
            wanted_poster_x = 0;
            sound_effect_play(2, 1, 4);
        } else if ((buttons & 0x20) && count > 1) {
            root->state_24->mode_03 = 4;
            wanted_poster_x = 0;
            sound_effect_play(2, 1, 4);
        } else if (buttons & 0x200) {
            root->state_24->mode_03 = 9;
            sound_effect_play(2, 1, 4);
        }
        break;
    case 9:
        shop_draw_command_list_panel(wanted_poster_x, wanted_poster_y, lbl_8034BB28, root->state_24->choice_04, 0);
        wanted_poster_x += 0x60;
        wanted_poster_y -= 0x60;
        if (wanted_poster_x >= 0x280) {
            wanted_poster_x = 0x280;
        }
        if (wanted_poster_y <= -0x280) {
            wanted_poster_y = -0x280;
        }
        if (wanted_poster_x == 0x280 && wanted_poster_y == -0x280) {
            root->state_24->mode_03 = 10;
        }
        break;
    case 10:
        root->state_19 = 10;
        root->state_24->mode_03 = 0;
        panel_record_start_transition(root->state_24->object_1F8->field_28, 6, lbl_8034BB18, 4);
        panel_record_set_animation_state(root->state_24->object_1F8->field_28, 15, 0);
        panel_record_start_y_move(root->state_24->object_20C->field_28, 6, lbl_8034BB2C, -1);
        panel_record_set_animation_state(root->state_24->object_20C->field_28, 15, 1);
        texture_cache_release_list(wanted_poster_picture->inner_04->handle_20, 1);
        arena_free_list0_clone(wanted_poster_picture);
        wanted_poster_picture = 0;
        wanted_list_release_resources();
        break;
    case 3:
        x = wanted_poster_x + 0x60;
        y = wanted_poster_y - 0x60;
        wanted_poster_x = x;
        wanted_poster_y = y;
        shop_draw_command_list_panel(x, y, lbl_8034BB28, root->state_24->choice_04, 0);
        if (wanted_poster_y <= -0x280) {
            wanted_poster_y = -0x280;
        }
        if (wanted_poster_x >= 0x2E0) {
            wanted_poster_x = 0x280;
            do {
                root->state_24->choice_04--;
                if (root->state_24->choice_04 < 0) {
                    root->state_24->choice_04 = 7;
                }
            } while (script_byte_variables[root->state_24->choice_04 + 0x64] == 0);
            root->state_24->mode_03 = 5;
        }
        break;
    case 4:
        x = wanted_poster_x + 0x60;
        y = wanted_poster_y - 0x60;
        wanted_poster_x = x;
        wanted_poster_y = y;
        shop_draw_command_list_panel(x, y, lbl_8034BB28, root->state_24->choice_04, 0);
        if (wanted_poster_y <= -0x280) {
            wanted_poster_y = -0x280;
        }
        if (wanted_poster_x >= 0x2E0) {
            wanted_poster_x = 0x280;
            do {
                root->state_24->choice_04++;
                if (root->state_24->choice_04 > 7) {
                    root->state_24->choice_04 = 0;
                }
            } while (script_byte_variables[root->state_24->choice_04 + 0x64] == 0);
            root->state_24->mode_03 = 5;
        }
        break;
    case 5:
        texture_cache_release_list(wanted_poster_picture->inner_04->handle_20, 1);
        arena_free_list0_clone(wanted_poster_picture);
        wanted_poster_picture = 0;
        fn_8025CB24(path, shop_wanted_list_choice_format, root->state_24->choice_04 + 1);
        if (script_byte_variables[root->state_24->choice_04 + 0x64] < 3) {
            fn_8025F0B0(path, &wanted_poster_early_suffix);
        } else {
            fn_8025F0B0(path, &wanted_poster_full_suffix);
        }
        wanted_poster_picture = model_load_with_textures(path);
        texture_cache_register_list(wanted_poster_picture->inner_04->handle_20);
        wanted_poster_x = 0x280;
        root->state_24->mode_03 = 6;
        sound_effect_play(2, 1, 4);
    case 6:
        shop_draw_command_list_panel(wanted_poster_x, wanted_poster_y, lbl_8034BB28, root->state_24->choice_04, 0);
        wanted_poster_x -= 0x60;
        wanted_poster_y += 0x60;
        if (wanted_poster_y >= 0) {
            wanted_poster_y = 0;
        }
        if (wanted_poster_x <= 0) {
            wanted_poster_x = 0;
            root->state_24->mode_03 = 2;
        }
        break;
    }
}
