typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct FieldMenuDrawBackdropColors {
    u8 pad_00[0x14];
    u32 color_14;
    u8 pad_18[0x30];
    u32 color_48;
} FieldMenuDrawBackdropColors;

typedef struct FieldMenuDrawBackdropResource {
    u8 pad_00[0x4];
    FieldMenuDrawBackdropColors *colors_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} FieldMenuDrawBackdropResource;

typedef struct FieldMenuDrawBackdropModel {
    u8 pad_00[0x74];
    f32 alpha_74;
} FieldMenuDrawBackdropModel;

typedef struct FieldMenuDrawBackdropScene {
    u8 pad_00[0x24];
    FieldMenuDrawBackdropModel **models_24;
} FieldMenuDrawBackdropScene;

typedef struct FieldMenuDrawBackdropState {
    u8 pad_00[0x34C];
    f32 fade_34C;
    f32 fade_350;
    f32 fade_354;
    f32 fade_358;
} FieldMenuDrawBackdropState;

typedef struct FieldMenuDrawBackdropGame {
    u8 pad_00[0x34C];
    s32 value_34C;
} FieldMenuDrawBackdropGame;

typedef struct FieldMenuDrawBackdropParty {
    u8 pad_00[0x2D0];
    s16 value_2D0;
} FieldMenuDrawBackdropParty;

extern FieldMenuDrawBackdropState menu_screen_table;
extern FieldMenuDrawBackdropGame game_progress;
extern FieldMenuDrawBackdropParty party_derived_stats;
extern void *field_menu_sprites0;
extern void *field_menu_sprites;
extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern FieldMenuDrawBackdropScene *field_menu_root;
extern f32 field_menu_pulse;
extern s8 menu_page_pulse_direction;
extern s8 field_menu_pulse_direction;

extern FieldMenuDrawBackdropResource *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_draw_quads_state2_default(FieldMenuDrawBackdropResource *resource, f32 depth, f32 z, f32 scale_x, f32 scale_y,
                        void *arg0, void *arg1, s32 flag);
extern void sprite_group_emit_menu_fourth(FieldMenuDrawBackdropResource *resource, f32 depth, f32 z, f32 scale_x, f32 scale_y,
                        void *arg0, void *arg1);
extern void menu_draw_eight_digit_number(s32 value, u32 color, s8 style, f32 x, f32 y, f32 depth);
extern s32 play_time_read(void);

void field_menu_draw_backdrop(void)
{
    struct ClockDisplay {
        s8 seconds;
        s16 minutes;
    } clock;
    FieldMenuDrawBackdropGame *game = &game_progress;
    FieldMenuDrawBackdropParty *party = &party_derived_stats;
    s32 value;
    s32 time;
    s32 total;
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++) {
            sprite_file_find_group(field_menu_sprites0, 0)->x_14 = (f32)(i * 64);
            sprite_file_find_group(field_menu_sprites0, 0)->y_18 = (f32)(j * 64);
            sprite_group_draw_quads_state2_default(sprite_file_find_group(field_menu_sprites0, 0), -10500.0f, 0.0f, 1.0f, 1.0f, 0, 0, 0);
        }
    }
    sprite_group_draw_quads_state2_default(sprite_file_find_group(field_menu_sprites2, 0), -10399.95f, 0.0f, 1.0f, 1.0f, 0, (void *)1, 1);
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0), -10399.9f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 1), -10399.9f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 2), -10399.9f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 3), -10300.0f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites3, 0xF), -10199.9f, 0.0f, 1.0f, 1.0f, 0, 0);

    sprite_file_find_group(field_menu_sprites, 0xE)->colors_04->color_14 = 0xFF201008;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0xE), -10199.85f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0xE)->colors_04->color_14 = 0xFFC8C8C8;
    sprite_file_find_group(field_menu_sprites, 0xE)->x_14 += 1.0f;
    sprite_file_find_group(field_menu_sprites, 0xE)->y_18 += 1.0f;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0xE), -10199.8f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0xE)->x_14 -= 1.0f;
    sprite_file_find_group(field_menu_sprites, 0xE)->y_18 -= 1.0f;

    sprite_file_find_group(field_menu_sprites, 0x11)->colors_04->color_14 = 0xFF201008;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0x11), -10199.85f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0x11)->colors_04->color_14 = 0xFFC8C8C8;
    sprite_file_find_group(field_menu_sprites, 0x11)->x_14 += 1.0f;
    sprite_file_find_group(field_menu_sprites, 0x11)->y_18 += 1.0f;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0x11), -10199.8f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0x11)->x_14 -= 1.0f;
    sprite_file_find_group(field_menu_sprites, 0x11)->y_18 -= 1.0f;

    field_menu_pulse += 0.06666667f * (f32)field_menu_pulse_direction;
    if (field_menu_pulse < 0.0f || 1.0f < field_menu_pulse) {
        field_menu_pulse_direction *= -1;
        field_menu_pulse += 0.06666667f * (f32)field_menu_pulse_direction;
    }

    sprite_file_find_group(field_menu_sprites, 0x10)->colors_04->color_14 = 0xFF201008;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0x10), -10199.85f, 0.0f, 1.0f, field_menu_pulse, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0x10)->colors_04->color_14 = 0xFFC8C8C8;
    sprite_file_find_group(field_menu_sprites, 0x10)->x_14 += 1.0f;
    sprite_file_find_group(field_menu_sprites, 0x10)->y_18 += 1.0f;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0x10), -10199.8f, 0.0f, 1.0f, field_menu_pulse, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0x10)->x_14 -= 1.0f;
    sprite_file_find_group(field_menu_sprites, 0x10)->y_18 -= 1.0f;

    sprite_file_find_group(field_menu_sprites, 0xF)->colors_04->color_14 = 0xFF201008;
    sprite_file_find_group(field_menu_sprites, 0xF)->colors_04->color_48 = 0xFF201008;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0xF), -10199.85f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0xF)->colors_04->color_14 = 0xFFC8C8C8;
    sprite_file_find_group(field_menu_sprites, 0xF)->colors_04->color_48 = 0xFFC8C8C8;
    sprite_file_find_group(field_menu_sprites, 0xF)->x_14 += 1.0f;
    sprite_file_find_group(field_menu_sprites, 0xF)->y_18 += 1.0f;
    sprite_group_emit_menu_fourth(sprite_file_find_group(field_menu_sprites, 0xF), -10199.8f, 0.0f, 1.0f, 1.0f, 0, 0);
    sprite_file_find_group(field_menu_sprites, 0xF)->x_14 -= 1.0f;
    sprite_file_find_group(field_menu_sprites, 0xF)->y_18 -= 1.0f;

    value = game->value_34C;
    time = play_time_read();
    if (3599999 < time) {
        time = 3599999;
    }
    total = time / 60;
    clock.minutes = total / 60;
    clock.seconds = total % 60;
    menu_draw_eight_digit_number(value, 0xFF201008, 1, 531.0f, 386.0f, -10199.85f);
    menu_draw_eight_digit_number(value, 0xFFC8C8C8, 1, 530.0f, 385.0f, -10199.8f);
    menu_draw_eight_digit_number(clock.seconds, 0xFF201008, 1, 439.0f, 411.0f, -10199.85f);
    menu_draw_eight_digit_number(clock.seconds, 0xFFC8C8C8, 1, 438.0f, 410.0f, -10199.8f);
    if (clock.seconds < 10) {
        menu_draw_eight_digit_number(0, 0xFF201008, 1, 425.0f, 411.0f, -10199.85f);
        menu_draw_eight_digit_number(0, 0xFFC8C8C8, 1, 424.0f, 410.0f, -10199.8f);
    }
    menu_draw_eight_digit_number(clock.minutes, 0xFF201008, 1, 404.0f, 411.0f, -10199.85f);
    menu_draw_eight_digit_number(clock.minutes, 0xFFC8C8C8, 1, 403.0f, 410.0f, -10199.8f);
    menu_draw_eight_digit_number((s32)(s16)party->value_2D0, 0xFF201008, 1, 589.0f, 411.0f, -10199.85f);
    menu_draw_eight_digit_number((s32)(s16)party->value_2D0, 0xFFC8C8C8, 1, 588.0f, 410.0f, -10199.8f);

    (*field_menu_root->models_24)->alpha_74 += (f32)menu_page_pulse_direction / 15.0f;
    if ((*field_menu_root->models_24)->alpha_74 < 0.0f ||
        1.0f < (*field_menu_root->models_24)->alpha_74) {
        menu_page_pulse_direction *= -1;
        (*field_menu_root->models_24)->alpha_74 += (f32)menu_page_pulse_direction / 15.0f;
    }

    menu_screen_table.fade_34C = menu_screen_table.fade_350 = menu_screen_table.fade_354 =
        menu_screen_table.fade_358 = 1.0f;
}
