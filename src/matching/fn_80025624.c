/* battle_wheel_menu_task: GC/1.3, -opt nocse,nodeadstore, fp_contract via pragma.
 * Exact size 0x14FC, 0 differ. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#pragma fp_contract on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef f32 Mtx44[4][4];

typedef struct TextStyle {
    u8 pad_00[0x14];
    u32 color_14;
} TextStyle;

typedef struct Text {
    u8 pad_00[4];
    TextStyle *style_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} Text;

typedef struct Menu {
    s8 *flags_00;
    s8 count_04;
    s8 selection_05;
    s8 event_06;
    s8 highlight_07;
    s8 mode_08;
    s8 arrows_09;
} Menu;

typedef struct Screen {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 phase_19;
    u8 pad_1A[6];
    f32 timer_20;
    Menu **menu_24;
    Text **texts_28;
} Screen;

extern void *battle_menu_sprites;
extern f32 battle_wheel_angles[7];
extern s32 battle_party_left_to_act;
extern s32 current_battle_phase;
extern s32 battle_wheel_title_state;
extern s32 battle_wheel_title_done;
extern s32 battle_wheel_turn_from;
extern Screen *battle_wheel_screen;
extern f32 battle_wheel_tilt_turn;
extern s32 battle_wheel_turn_direction;
extern s32 battle_wheel_turn_frames;
extern s32 battle_wheel_rebuild_step;
extern s32 battle_wheel_blink_direction;
extern s32 battle_wheel_label_flash;
extern f32 battle_wheel_angle;
extern f32 battle_wheel_blink;
extern f32 battle_wheel_help_fade;
extern f32 battle_wheel_help_fade_in;
extern f32 battle_wheel_tilt;
extern f32 battle_wheel_label_fade;
extern f32 battle_wheel_label_fade_in;
extern s8 battle_wheel_menu_mode;

extern const f32 lbl_80348340; /* 0.0 */
extern const f32 lbl_80348344; /* -1.3 */
extern const f64 lbl_80348348; /* 1.0 */
extern const f64 lbl_80348350; /* 0.0 */
extern const f32 lbl_80348358; /* 15.0 */
extern const f32 lbl_80348360; /* 1.0 */
extern const f32 lbl_80348368; /* 0.5 */
extern const f32 lbl_803483A4; /* 30.0 */
extern const f32 lbl_803483B0; /* -1.2 */
extern const f32 lbl_803483D0; /* 0.001 */
extern const f32 lbl_803483E0; /* -1.09 */
extern const f32 lbl_80348408; /* -1.188 */
extern const f32 lbl_8034840C; /* 19.0 */
extern const f32 lbl_80348410; /* 102.0 */
extern const f32 lbl_80348414; /* 381.0 */
extern const f32 lbl_80348418; /* 60.0 */
extern const f32 lbl_8034841C; /* 182.04445 */
extern const f32 lbl_80348420; /* -180.0 */
extern const f32 lbl_80348424; /* -360.0 */
extern const f32 lbl_80348428; /* -540.0 */
extern const f32 lbl_8034842C; /* -720.0 */
extern const f32 lbl_80348430; /* -900.0 */
extern const f32 lbl_80348434; /* -1080.0 */
extern const f32 lbl_80348438; /* -1260.0 */
extern const f32 lbl_8034843C; /* 180.0 */
extern const f32 lbl_80348440; /* 6.0 */
extern const f32 lbl_80348444; /* -15.0 */
extern const f32 lbl_80348448; /* 1/3 */

extern void *arena_allocate_tracked(u32 size);
extern Text *sprite_file_find_group(void *table, u32 id);
extern Text *sprite_copy_draw_context_head(Text *text);
extern void sprite_arena_release(Text *text);
extern void sprite_group_emit_battle_menu(Text *text, u32 arg1, u32 arg2, f32 x, f32 y, f32 width, f32 height);
extern void title_text_radial_layout(Text **texts, s32 count, f32 *offsets);
extern void title_text_rebuild_for_mode(Text **texts, s32 count, s32 step);
extern void battle_wheel_menu_help_texts(Screen *screen, Text **label, Text **next, Text **cursor, s32 direction);
extern s32 title_text_step(Screen *screen, s32 *state);
extern void render_matrix_set_identity(Mtx44 matrix);
extern void render_matrix_rotate_about_axis(Mtx44 matrix, Vec3f *axis, s32 angle);
extern void render_matrix_transform_point(Mtx44 matrix, Vec3f *input, Vec3f *output);

#define LOAD_TEXT(id) sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, (id)))
#define MENU (*screen->menu_24)

void battle_wheel_menu_task(Screen *screen)
{
    Mtx44 matrix;
    Vec3f point;
    Vec3f rotated;
    Vec3f axis;
    Text *text;
    Text *next;
    Text *cursor;
    s32 i;
    f32 angle;
    f32 alpha;
    f32 one;
    f32 blink;
    f32 previous;
    f32 level;
    s32 target;
    s32 direction;
    u8 shade;
    Menu *menu;

    switch (screen->phase_19) {
    case 0:
    case 0xFE:
        battle_wheel_screen = screen;
        screen->texts_28 = arena_allocate_tracked(22 * sizeof(Text *));
        screen->texts_28[0] = LOAD_TEXT(0x0D);
        screen->texts_28[1] = LOAD_TEXT(0x0F);
        screen->texts_28[2] = LOAD_TEXT(0x11);
        screen->texts_28[3] = LOAD_TEXT(0x0B);
        screen->texts_28[4] = LOAD_TEXT(0x0C);
        screen->texts_28[5] = LOAD_TEXT(0x0E);
        screen->texts_28[6] = LOAD_TEXT(0x10);
        screen->texts_28[7] = LOAD_TEXT(0x34);
        screen->texts_28[8] = LOAD_TEXT(0x36);
        screen->texts_28[9] = LOAD_TEXT(0x38);
        screen->texts_28[10] = LOAD_TEXT(0x32);
        screen->texts_28[11] = LOAD_TEXT(0x33);
        screen->texts_28[12] = LOAD_TEXT(0x35);
        screen->texts_28[13] = LOAD_TEXT(0x37);
        screen->texts_28[14] = LOAD_TEXT(0x15);
        screen->texts_28[17] = LOAD_TEXT(0x15);
        screen->texts_28[15] = LOAD_TEXT(0x1F);
        screen->texts_28[16] = LOAD_TEXT(0x20);
        screen->texts_28[18] = LOAD_TEXT(0x0A);
        screen->texts_28[19] = LOAD_TEXT(0x09);
        screen->texts_28[20] = LOAD_TEXT(0x1D);
        screen->texts_28[21] = LOAD_TEXT(0x1E);
        title_text_radial_layout(screen->texts_28, MENU->count_04, battle_wheel_angles);
        battle_wheel_turn_direction = 0;
        battle_wheel_turn_frames = 0;
        battle_wheel_turn_from = 0;
        battle_wheel_menu_mode = MENU->mode_08;
        battle_wheel_blink = lbl_80348340;
        battle_wheel_help_fade = lbl_80348360;
        battle_wheel_help_fade_in = lbl_80348360;
        battle_wheel_blink_direction = 1;
        battle_wheel_label_fade = lbl_80348360;
        battle_wheel_label_fade_in = lbl_80348360;
        battle_wheel_angle = lbl_80348340;
        battle_wheel_tilt = lbl_80348340;
        battle_wheel_rebuild_step = 0;
        battle_wheel_tilt_turn = lbl_80348340;
        battle_wheel_label_flash = 0;
        battle_wheel_title_state = 0;
        battle_wheel_title_done = 0;
        screen->timer_20 = lbl_80348344;
        screen->phase_19 = 4;
        break;
    case 1:
        break;
    case 2:
        if (title_text_step(screen, &battle_wheel_title_state) == 1) {
            MENU->selection_05 = 3;
            screen->phase_19 = 4;
            battle_wheel_title_done = 1;
        }
        break;
    case 3:
        if (battle_wheel_screen != screen) {
            battle_wheel_screen = 0;
        }
        battle_wheel_rebuild_step++;
        title_text_rebuild_for_mode(screen->texts_28, MENU->count_04, battle_wheel_rebuild_step);
        title_text_radial_layout(screen->texts_28, MENU->count_04, battle_wheel_angles);
        if (battle_wheel_rebuild_step == 2) {
            for (i = 0; i < 7; i++) {
                sprite_arena_release(screen->texts_28[i]);
                screen->texts_28[i] = 0;
            }
            screen->texts_28[0] = LOAD_TEXT(0x0D);
            screen->texts_28[1] = LOAD_TEXT(0x0F);
            screen->texts_28[2] = LOAD_TEXT(0x11);
            screen->texts_28[3] = LOAD_TEXT(0x0B);
            screen->texts_28[4] = LOAD_TEXT(0x0C);
            screen->texts_28[5] = LOAD_TEXT(0x0E);
            if (battle_wheel_title_done == 1 && MENU->mode_08 == 0) {
                screen->texts_28[6] = LOAD_TEXT(0x12);
            } else {
                screen->texts_28[6] = LOAD_TEXT(0x10);
            }
            title_text_radial_layout(screen->texts_28, MENU->count_04, battle_wheel_angles);
            screen->phase_19 = 4;
        }
        break;
    case 4:
        if (battle_party_left_to_act == 0) {
            if (battle_wheel_title_state == 0 && MENU->flags_00[6] == 2) {
                MENU->selection_05 = -1;
                screen->phase_19 = 2;
                MENU->event_06 = 0;
            }
            menu = *screen->menu_24;
            if (battle_wheel_menu_mode != menu->mode_08) {
                battle_wheel_angle = lbl_80348340;
                battle_wheel_tilt = lbl_80348340;
                screen->phase_19 = 3;
                battle_wheel_rebuild_step = 0;
                if (battle_wheel_title_done == 1) {
                    if (MENU->mode_08 != 0) {
                        sprite_arena_release(screen->texts_28[6]);
                        screen->texts_28[6] = LOAD_TEXT(0x10);
                        sprite_arena_release(screen->texts_28[13]);
                        screen->texts_28[13] = LOAD_TEXT(0x37);
                    } else {
                        sprite_arena_release(screen->texts_28[6]);
                        screen->texts_28[6] = LOAD_TEXT(0x12);
                        sprite_arena_release(screen->texts_28[13]);
                        screen->texts_28[13] = LOAD_TEXT(0x39);
                    }
                }
                title_text_rebuild_for_mode(screen->texts_28, MENU->count_04, battle_wheel_rebuild_step);
                title_text_radial_layout(screen->texts_28, MENU->count_04, battle_wheel_angles);
                for (i = 0; i < 7; i++) {
                    text = screen->texts_28[i];
                    if (MENU->flags_00[i] == 0) {
                        sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_wheel_angles[i], lbl_80348368, lbl_80348360);
                    } else {
                        sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_wheel_angles[i], lbl_80348360, lbl_80348360);
                    }
                }
                sprite_group_emit_battle_menu(screen->texts_28[20], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
                sprite_group_emit_battle_menu(screen->texts_28[21], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
                sprite_group_emit_battle_menu(screen->texts_28[19], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
                sprite_group_emit_battle_menu(screen->texts_28[18], 0, 0, lbl_803483D0 * (f32)(i + 1) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
                battle_wheel_menu_mode = MENU->mode_08;
                return;
            }

            switch (menu->event_06) {
            case 0:
                break;
            case 1:
                battle_wheel_turn_direction = -1;
                battle_wheel_turn_frames = 3;
                battle_wheel_turn_from = MENU->selection_05;
                break;
            case 2:
                battle_wheel_turn_direction = 1;
                battle_wheel_turn_frames = 3;
                battle_wheel_turn_from = MENU->selection_05;
                break;
            }

            if (battle_wheel_turn_direction != 0) {
                battle_wheel_turn_frames--;
                axis.x = lbl_80348340;
                axis.y = lbl_80348340;
                axis.z = lbl_80348360;
                for (i = 0; i < MENU->count_04; i++) {
                    point.x = (lbl_8034840C + screen->texts_28[i]->x_14) - lbl_80348410;
                    point.y = (lbl_8034840C + screen->texts_28[i]->y_18) - lbl_80348414;
                    point.z = lbl_80348340;
                    render_matrix_set_identity(matrix);
                    render_matrix_rotate_about_axis(matrix, &axis, -battle_wheel_turn_direction * -0x71C);
                    render_matrix_transform_point(matrix, &point, &rotated);
                    screen->texts_28[i]->x_14 = lbl_80348410 + (rotated.x - lbl_8034840C);
                    screen->texts_28[i]->y_18 = lbl_80348414 + (rotated.y - lbl_8034840C);
                }
                direction = battle_wheel_turn_direction;
                angle = battle_wheel_angle += lbl_80348418 * (f32)direction;
                battle_wheel_angles[0] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348420));
                battle_wheel_angles[1] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348424));
                battle_wheel_angles[2] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348428));
                battle_wheel_angles[3] = (f32)(s32)(lbl_8034841C * (angle + lbl_8034842C));
                battle_wheel_angles[4] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348430));
                battle_wheel_angles[5] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348434));
                battle_wheel_angles[6] = (f32)(s32)(lbl_8034841C * (angle + lbl_80348438));
                if (lbl_803483A4 + angle <= lbl_8034843C || lbl_80348340 <= angle - lbl_803483A4) {
                    if ((s32)angle == 0) {
                        battle_wheel_angle = lbl_80348340;
                    }
                    if ((s32)battle_wheel_angle == -121) {
                        battle_wheel_angle = lbl_8034843C;
                    }
                }
                if (battle_wheel_turn_frames <= 0) {
                    MENU->selection_05 = battle_wheel_turn_from + direction;
                    if (MENU->selection_05 < 0) {
                        MENU->selection_05 = 6;
                    }
                    if (MENU->selection_05 >= 7) {
                        MENU->selection_05 = 0;
                    }
                    battle_wheel_turn_direction = 0;
                } else {
                    MENU->selection_05 = -1;
                }
                battle_wheel_tilt = (battle_wheel_angle / lbl_80348440) / 2.0f;
                battle_wheel_tilt_turn = (f32)(s32)(lbl_8034841C * ((lbl_80348444 * battle_wheel_tilt) / lbl_80348358));
            }

            cursor = 0;
            next = 0;
            text = 0;
            battle_wheel_menu_help_texts(screen, &text, &next, &cursor, battle_wheel_turn_direction);
            if ((u32)screen->texts_28[14] > 0x8CFFFFFF) {
                screen->texts_28[14] = 0;
                screen->texts_28[14] = 0;
            }
            sprite_arena_release(screen->texts_28[14]);
            screen->texts_28[14] = 0;
            if (text == 0) {
                text = 0;
            }
            screen->texts_28[14] = sprite_copy_draw_context_head(text);
            if (battle_wheel_turn_direction != 0) {
                if (next == 0) {
                    next = 0;
                }
                sprite_arena_release(screen->texts_28[17]);
                screen->texts_28[17] = 0;
                screen->texts_28[17] = sprite_copy_draw_context_head(next);
            }

            for (i = 0; i < 7; i++) {
                text = screen->texts_28[i];
                if (MENU->flags_00[i] == 0) {
                    sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_wheel_angles[i], lbl_80348368, lbl_80348360);
                } else {
                    sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_wheel_angles[i], lbl_80348360, lbl_80348360);
                }
            }
            text = screen->texts_28[20];
            sprite_group_emit_battle_menu(text, 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
            text = screen->texts_28[21];
            sprite_group_emit_battle_menu(text, 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
            text = screen->texts_28[19];
            sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_wheel_tilt_turn, lbl_80348360, lbl_80348360);
            text = screen->texts_28[18];
            sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)(i + 1) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);

            if (MENU->selection_05 != -1) {
                alpha = lbl_80348360;
                battle_wheel_label_fade = alpha;
                text = screen->texts_28[MENU->selection_05 + 7];
                if (MENU->highlight_07 != 0) {
                    text->style_04->color_14 = 0xFFC8C8C8;
                    sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)(i + 2) + lbl_803483B0, lbl_80348340, alpha, alpha);
                    battle_wheel_label_flash = 0;
                } else {
                    if (battle_wheel_label_flash >= 0 && battle_wheel_label_flash < 3) {
                        u8 red, green, blue, opacity;

                        shade = (3 - battle_wheel_label_flash) * 21 + 0xC0;
                        red = shade;
                        green = shade;
                        blue = 0xC0;
                        opacity = 0xFF;
                        text->style_04->color_14 = (opacity << 24) + (red << 16) + (green << 8) + blue;
                        sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)(i + 2) + lbl_803483B0, lbl_80348340, alpha, alpha);
                    } else {
                        text->style_04->color_14 = 0xFFC8C8C8;
                        sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)(i + 2) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
                        battle_wheel_label_flash = 4;
                    }
                    battle_wheel_label_flash++;
                }
            } else {
                one = lbl_80348360;
                previous = battle_wheel_label_fade;
                level = previous - lbl_80348448;
                battle_wheel_label_flash = 0;
                battle_wheel_label_fade = level;
                battle_wheel_label_fade_in = one - level;
                if (MENU->selection_05 == -1) {
                    if (MENU->flags_00[battle_wheel_turn_from] == 0) {
                        alpha = lbl_80348368;
                    } else {
                        alpha = one;
                    }
                } else {
                    battle_wheel_label_fade = one;
                    alpha = lbl_80348368;
                }
                text = cursor;
                cursor->style_04->color_14 = 0xFFC8C8C8;
                sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)(i + 2) + lbl_803483B0, lbl_80348340, alpha, level);
            }

            if (MENU->selection_05 == -1 || MENU->flags_00[MENU->selection_05] == 0) {
                one = lbl_80348360;
                battle_wheel_help_fade -= lbl_80348448;
                battle_wheel_help_fade_in = one - battle_wheel_help_fade;
                if (MENU->selection_05 == -1) {
                    if (MENU->flags_00[battle_wheel_turn_from] == 0) {
                        alpha = lbl_80348368;
                    } else {
                        alpha = one;
                    }
                } else {
                    battle_wheel_help_fade = one;
                    alpha = lbl_80348368;
                }
            } else {
                alpha = lbl_80348360;
                battle_wheel_help_fade = alpha;
            }
            sprite_group_emit_battle_menu(screen->texts_28[14], 0, 0, lbl_803483D0 * (f32)(i + 3) + lbl_803483B0, lbl_80348340, alpha, battle_wheel_help_fade);

            if (battle_wheel_turn_direction != 0) {
                target = battle_wheel_turn_from + battle_wheel_turn_direction;
                if (target < 0) {
                    target += 7;
                } else if (target > 6) {
                    target -= 7;
                }
                if (MENU->flags_00[target] == 0) {
                    alpha = lbl_80348368;
                } else {
                    alpha = lbl_80348360;
                }
                sprite_group_emit_battle_menu(screen->texts_28[17], 0, 0, lbl_803483D0 * (f32)(i + 4) + lbl_803483B0, lbl_80348340, alpha, battle_wheel_help_fade_in);
            }

            if (MENU->arrows_09 == 1) {
                switch (battle_wheel_turn_direction) {
                case 0:
                    blink = battle_wheel_blink;
                    if (blink > lbl_80348348 || lbl_80348350 > blink) {
                        battle_wheel_blink_direction *= -1;
                    }
                    sprite_group_emit_battle_menu(screen->texts_28[15], 0, 1, lbl_803483E0, lbl_80348340, lbl_80348360, blink);
                    sprite_group_emit_battle_menu(screen->texts_28[16], 0, 1, lbl_803483E0, lbl_80348340, lbl_80348360, battle_wheel_blink);
                    battle_wheel_blink += (f32)battle_wheel_blink_direction / lbl_80348358;
                    break;
                case 1:
                    battle_wheel_blink_direction = 1;
                    battle_wheel_blink = lbl_80348360;
                    sprite_group_emit_battle_menu(screen->texts_28[16], 0, 1, lbl_803483E0, lbl_80348340, lbl_80348360, battle_wheel_blink);
                    battle_wheel_blink = lbl_80348340;
                    break;
                case -1:
                    battle_wheel_blink_direction = 1;
                    battle_wheel_blink = lbl_80348360;
                    sprite_group_emit_battle_menu(screen->texts_28[15], 0, 1, lbl_803483E0, lbl_80348340, lbl_80348360, battle_wheel_blink);
                    battle_wheel_blink = lbl_80348340;
                    break;
                }
            } else {
                battle_wheel_blink_direction = -1;
                battle_wheel_blink = lbl_80348340;
            }
            battle_wheel_menu_mode = MENU->mode_08;
        }
        if (current_battle_phase == 4) {
            battle_wheel_title_state = 0;
            battle_wheel_title_done = 0;
        }
        break;
    case 5:
        for (i = 0; i < 22; i++) {
            sprite_arena_release(screen->texts_28[i]);
        }
        screen->phase_19 = 0xFF;
        break;
    case 0xFF:
        screen->flags_18 |= 0x40;
        break;
    }
}
