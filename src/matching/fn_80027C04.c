typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#pragma fp_contract on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleGaugeHudTaskAnim {
    u8 pad_00[4];
    f32 base_04;
    u8 pad_08[4];
    f32 value_0C;
    u8 pad_10[4];
    u32 color_14;
} BattleGaugeHudTaskAnim;

typedef struct BattleGaugeHudTaskSprite {
    u8 pad_00[4];
    BattleGaugeHudTaskAnim *anim_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} BattleGaugeHudTaskSprite;

typedef struct BattleGaugeHudTaskWork {
    BattleGaugeHudTaskSprite *items[21];
} BattleGaugeHudTaskWork;

typedef struct BattleGaugeHudTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    f32 value_20;
    BattleGaugeHudTaskWork *work_24;
} BattleGaugeHudTaskTask;

typedef struct BattleGaugeHudTaskStats {
    u8 pad_00[6];
    s16 total_06;
    s16 value_08;
    s16 count_0A;
} BattleGaugeHudTaskStats;

typedef struct BattleGaugeHudTaskGauge {
    s32 state;
    f32 total_04;
    f32 value_08;
    f32 count_0C;
    f32 field_10;
} BattleGaugeHudTaskGauge;

typedef struct BattleGaugeHudTaskMessage {
    u8 pad_00[0xB];
    char text_0B[1];
} BattleGaugeHudTaskMessage;

extern BattleGaugeHudTaskStats *party_spirit;
extern void *battle_menu_sprites;
extern s32 battle_party_left_to_act;
extern s32 battle_selected_slot;
extern s32 party_gauge_hud_task;
extern s32 battle_wheel_title_done;
extern f32 battle_gauge_blink;
extern f32 battle_gauge_dial_angle;
extern s32 battle_gauge_redraw;
extern s32 battle_gauge_blink_direction;
extern s32 battle_gauge_last_member;
extern s32 battle_gauge_dial_turn;
extern s32 battle_gauge_kind;
extern s32 battle_gauge_mode;
extern BattleGaugeHudTaskGauge party_gauge_animator;
extern u8 game_progress[];

extern s32 battle_frame_counter_phase(void);
extern f32 battle_gauge_animate_value(BattleGaugeHudTaskGauge *gauge);
extern BattleGaugeHudTaskMessage *battle_log_message_step(void);
extern s32 battle_selected_command_state(void);
extern void *sprite_file_find_group(void *table, u32 index);
extern BattleGaugeHudTaskSprite *sprite_copy_draw_context_head(void *resource);
extern void sprite_arena_release(void *allocation);
extern void sprite_group_emit_battle_menu(void *icon, u32 arg1, u32 arg2, f32 value0, f32 value1, f32 value2, f32 value3);
extern void *arena_allocate_tracked(u32 size);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void *text_queue_at_position(s32 x, s32 y, const char *text);
extern void text_queue_number(s32 x, s32 y, s32 value, s32 format);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_about_axis(void *matrix, Vec3f *axis, s32 angle);
extern void render_matrix_transform_point(void *matrix, Vec3f *input, Vec3f *output);

void battle_gauge_hud_task(BattleGaugeHudTaskTask *task)
{
    /* Stack-local 4x4 matrix, as in accepted point_back_along_rotation and map_cells_mark_visited; the
       matrix helpers use only its first three rows. */
    f32 matrix[4][4];
    Vec3f point;
    Vec3f out;
    Vec3f axis;
    s32 total;
    s32 count;
    s32 kind;
    s32 fill;
    s32 mode;
    s32 tens;
    s32 n; /* ones digit; the same local is the case-3 teardown index */
    u32 color;
    s32 i;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    f32 over;
    f32 under;
    f32 value;
    f32 angle;
    f32 turn;
    f32 ratio;
    BattleGaugeHudTaskSprite *sprite; /* dial sprite, then the bar sprite */
    BattleGaugeHudTaskAnim *bar_anim;
    BattleGaugeHudTaskSprite *digit;
    s32 member;

    total = party_spirit->total_06;
    count = party_spirit->count_0A;
    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->work_24 = arena_allocate_tracked(0x4C);
        task->work_24->items[0] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 8));
        task->work_24->items[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0));
        task->work_24->items[2] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 1));
        task->work_24->items[3] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 2));
        task->work_24->items[4] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 3));
        task->work_24->items[5] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 5));
        task->work_24->items[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 6));
        task->work_24->items[7] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 7));
        task->work_24->items[8] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 7));
        task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 8));
        task->work_24->items[10] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 4));
        task->work_24->items[11] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x23));
        task->work_24->items[12] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x24));
        task->work_24->items[13] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x25));
        task->work_24->items[14] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x26));
        task->work_24->items[15] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x27));
        task->work_24->items[16] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x28));
        task->work_24->items[17] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x29));
        task->work_24->items[18] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2A));
        task->work_24->items[19] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2B));
        task->work_24->items[20] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2C));
        i = 0;
        member = 0;
        while (member != -1 && i < 4) {
            member = (s8)game_progress[0x328 + i];
            i++;
        }
        battle_gauge_last_member = member == -1 ? i - 1 : i;
        battle_gauge_blink_direction = -1;
        battle_gauge_redraw = 1;
        party_gauge_animator.state = 0;
        party_gauge_animator.total_04 = party_spirit->total_06;
        party_gauge_animator.value_08 = party_spirit->value_08;
        party_gauge_animator.count_0C = party_spirit->count_0A;
        task->value_20 = -1.3f;
        /* fall through */
    case 1:
        battle_gauge_blink = 1.0f;
        battle_gauge_dial_angle = -121.4f;
        battle_gauge_dial_turn = 0;
        task->work_24->items[0]->x_14 = 84.0f;
        task->work_24->items[0]->y_18 = 37.0f;
        battle_gauge_mode = battle_party_left_to_act;
        battle_gauge_kind = -1;
        task->state_19 = 2;
        break;
    case 2:
        value = party_spirit->value_08;
        mode = battle_party_left_to_act;
        switch (battle_frame_counter_phase()) {
        case 0:
            value = battle_gauge_animate_value(&party_gauge_animator);
            battle_gauge_redraw = 1;
            break;
        case 1:
            battle_gauge_redraw = 0;
            break;
        case 2:
            value = battle_gauge_animate_value(&party_gauge_animator);
            battle_gauge_redraw = 1;
            break;
        case 3: {
            BattleGaugeHudTaskMessage *message = battle_log_message_step();
            f32 scale = text_style_get_depth();

            text_style_set_depth(-1.199f);
            text_queue_at_position(0xE0, 0x27, message->text_0B);
            text_style_set_depth(scale);
            sprite_group_emit_battle_menu(sprite_file_find_group(battle_menu_sprites, 0x67), 0, 0, -1.2f, 0.0f, 1.0f, 1.0f);
            battle_gauge_redraw = 0;
            break;
        }
        case 4:
            value = battle_gauge_animate_value(&party_gauge_animator);
            battle_gauge_redraw = 1;
            break;
        default:
            battle_gauge_redraw = 1;
            break;
        }

        kind = battle_selected_command_state();
        if (battle_gauge_kind != kind) {
            sprite_arena_release(task->work_24->items[9]);
            task->work_24->items[9] = 0;
            switch (kind) {
            case 3:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xB));
                break;
            case 1:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xF));
                break;
            case 4:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xC));
                break;
            case 5:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xE));
                break;
            case 0:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xD));
                break;
            case 6:
                if (battle_wheel_title_done == 1 && battle_selected_slot == 0) {
                    task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x12));
                } else {
                    task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x10));
                }
                break;
            case 2:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x11));
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            default:
                task->work_24->items[9] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0xB));
                break;
            }
        }
        battle_gauge_kind = kind;

        if (battle_gauge_mode != mode) {
            if (mode == 1) {
                battle_gauge_dial_turn = -1;
                battle_gauge_dial_angle = -121.4f;
                task->work_24->items[0]->x_14 = 84.0f;
                task->work_24->items[0]->y_18 = 37.0f;
            } else {
                battle_gauge_dial_turn = 1;
            }
        }

        sprite = task->work_24->items[0];
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        point.x = (19.0f + sprite->x_14) - 51.0f;
        point.y = (19.0f + sprite->y_18) - 57.0f;
        point.z = 0.0f;
        render_matrix_set_identity(matrix);
        render_matrix_rotate_about_axis(matrix, &axis, battle_gauge_dial_turn * -0xA4F);
        render_matrix_transform_point(matrix, &point, &out);
        sprite->x_14 = 51.0f + (out.x - 19.0f);
        sprite->y_18 = 57.0f + (out.y - 19.0f);
        angle = -40.466667f * (f32)battle_gauge_dial_turn + battle_gauge_dial_angle;
        battle_gauge_dial_angle = angle;
        turn = (s32)(182.04445f * angle);
        if (-20.233334f + angle <= -121.4f || 0.0f <= angle - -20.233334f) {
            battle_gauge_dial_turn = 0;
            if ((s32)angle == 0) {
                battle_gauge_dial_angle = 0.0f;
            }
            if ((s32)battle_gauge_dial_angle == -121) {
                battle_gauge_kind = -1;
                battle_gauge_dial_angle = -121.4f;
            }
        }
        battle_gauge_mode = mode;

        fill = 500.0f * value / (f32)total;
        task->work_24->items[4]->anim_04->value_0C =
            task->work_24->items[4]->anim_04->base_04 + (f32)fill;
        task->work_24->items[9]->x_14 = task->work_24->items[0]->x_14;
        task->work_24->items[9]->y_18 = task->work_24->items[0]->y_18;
        if (battle_gauge_redraw == 1) {
            sprite_group_emit_battle_menu(task->work_24->items[9], 0, 0, -1.199f, turn, 1.0f, 1.0f);
            over = 500.0f * (f32)(s32)((f32)count - value);
            under = 500.0f * (value - (f32)(s32)(value - (f32)count));
            for (i = 0; i < 10; i++) {
                if (i != 9 && i != 0) {
                    if (i == 4) {
                        if (battle_gauge_last_member > battle_selected_slot) {
                            sprite = task->work_24->items[10];
                            bar_anim = sprite->anim_04;
                            sprite->x_14 = (f32)fill + ((BattleGaugeHudTaskSprite *)sprite_file_find_group(battle_menu_sprites, 3))->x_14;
                            fill = over / (f32)total;
                            bar_anim->value_0C = bar_anim->base_04 + (f32)fill;
                            if (fill < 0) {
                                bar_anim->color_14 = 0xB4FF6400;
                                if (battle_gauge_redraw == 1) {
                                    sprite_group_emit_battle_menu(task->work_24->items[10], 0, 1, -1.189f, 0.0f,
                                                1.0f, 1.0f);
                                }
                                fill = under / (f32)total;
                                task->work_24->items[4]->anim_04->value_0C =
                                    task->work_24->items[4]->anim_04->base_04 + (f32)fill;
                            }
                        }
                        sprite_group_emit_battle_menu(task->work_24->items[i], 0, 1, 0.001f * (f32)(i + 1) + -1.2f,
                                    0.0f, 1.0f, 1.0f);
                    } else {
                        sprite_group_emit_battle_menu(task->work_24->items[i], 0, 0, 0.001f * (f32)(i + 1) + -1.2f,
                                    0.0f, 1.0f, 1.0f);
                    }
                }
            }
        }

        if (battle_gauge_last_member > battle_selected_slot && count != (s32)value) {
            tens = count / 10;
            n = count % 10;
            if (battle_gauge_blink > 1.0 || 0.0 > battle_gauge_blink) {
                battle_gauge_blink_direction *= -1;
            }
            ratio = (f32)count / (f32)total;
            if (ratio > 0.5f) {
                alpha = 0xFA;
                blue = 0x20;
                red = (s32)(376.0f * (1.0f - ratio)) + 0x20;
                green = 0xFA - (s32)(100.0f * (1.0f - ratio));
            } else {
                alpha = 0xFA;
                blue = 0x20;
                red = (s32)(30.0f * -(2.0f * ratio - 1.0f)) + 0xDC;
                green = 200 - (s32)(168.0f * -(2.0f * ratio - 1.0f));
            }
            color = ((u32)alpha << 24) + ((u32)red << 16) + ((u32)green << 8) + blue;
            battle_gauge_blink += (f32)battle_gauge_blink_direction / 15.0f;
        } else {
            s32 whole;

            battle_gauge_blink = 1.0f;
            whole = value;
            ratio = value / (f32)total;
            battle_gauge_blink_direction = -1;
            tens = whole / 10;
            n = whole % 10;
            if (ratio > 0.5f) {
                alpha = 0xFA;
                blue = 0x20;
                red = (s32)(376.0f * (1.0f - ratio)) + 0x20;
                green = 0xFA - (s32)(100.0f * (1.0f - ratio));
            } else {
                alpha = 0xFA;
                blue = 0x20;
                red = (s32)(30.0f * -(2.0f * ratio - 1.0f)) + 0xDC;
                green = 200 - (s32)(168.0f * -(2.0f * ratio - 1.0f));
            }
            color = ((u32)alpha << 24) + ((u32)red << 16) + ((u32)green << 8) + blue;
        }
        if (tens != 0) {
            BattleGaugeHudTaskSprite *base = sprite_file_find_group(battle_menu_sprites, 0x23);

            digit = task->work_24->items[11 + tens];
            digit->x_14 = base->x_14;
            task->work_24->items[11 + tens]->anim_04->color_14 = color;
            if (battle_gauge_redraw == 1) {
                sprite_group_emit_battle_menu(task->work_24->items[11 + tens], 0, 0, -1.189f, 0.0f, 1.0f,
                            battle_gauge_blink);
            }
        }
        task->work_24->items[11 + n]->x_14 =
            16.0f + ((BattleGaugeHudTaskSprite *)sprite_file_find_group(battle_menu_sprites, 0x23))->x_14;
        task->work_24->items[11 + n]->anim_04->color_14 = color;
        if (battle_gauge_redraw == 1) {
            f32 scale;

            sprite_group_emit_battle_menu(task->work_24->items[11 + n], 0, 0, -1.189f, 0.0f, 1.0f, battle_gauge_blink);
            scale = text_style_get_depth();
            text_style_set_depth(-1.188f);
            text_queue_at_position(0x45, 0x28, "/");
            text_queue_number(0x51, 0x28, total, 0xC002);
            text_style_set_depth(scale);
        }
        break;
    case 3:
        for (n = 0; n < 0x13; n++) {
            sprite_arena_release(task->work_24->items[n]);
            task->work_24->items[n] = 0;
        }
        task->state_19 = 0xFF;
        /* fall through */
    case 0xFF:
        task->flags_18 |= 0x40;
        party_gauge_hud_task = 0;
        break;
    }
}
