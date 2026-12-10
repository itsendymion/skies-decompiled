typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef union Vec3 {
    struct {
        f32 x;
        f32 y;
        f32 z;
    } value;
    f32 component[3];
} Vec3;

typedef struct RenderContext {
    u32 words_00[3];
    f32 time_0c;
    u32 words_10[6];
} RenderContext;

typedef struct RouteObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x1F];
    Vec3 position_38;
} RouteObject;

typedef struct Model {
    u8 pad_00[4];
    u32 frame_count_04;
} Model;

typedef struct Task Task;

typedef struct Payload {
    RouteObject *owner_00;
    void *render_object_04;
    void *resource_08;
    Model *model_0c;
    void *animation_10;
    Vec3 *position_14;
    Vec3 offset_18;
    Vec3 motion_24;
    f32 motion_bound_30;
    s32 *rotation_source_34;
    s32 rotation_38[3];
    Vec3 scale_44;
    f32 progress_50;
    f32 progress_step_54;
    f32 proximity_58;
    f32 random_amplitude_5c;
    void *completion_handle_60;
    s32 field_64;
    s32 countdown_68;
    s32 trigger_frame_6c;
    s32 pad_70;
    s32 motion_mode_74;
    s32 record_id_78;
    s32 outcome_7c;
    s32 *time_offset_80;
    s32 *signal_84;
} Payload;

struct Task {
    void *callback_00;
    Task *next_04;
    Task *parent_08;
    void *context_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1a;
    u8 child_count_1b;
    u32 field_1c;
    f32 field_20;
    Payload *payload_24;
};

typedef struct GlobalState {
    u8 pad_00[0x38];
    Vec3 position_38;
} GlobalState;

typedef struct SystemState {
    u8 pad_00[0x88];
    u32 flags_88;
} SystemState;

extern const f32 lbl_803491C0;
extern const f32 lbl_803491C4;
extern const f64 lbl_803491E0;
extern const f32 lbl_803491EC;
extern const f32 lbl_803491FC;
extern const f32 lbl_80349200;
extern const f32 lbl_80349204;
extern const f32 lbl_80349208;

extern SystemState event_flag_bits;
extern u8 field_script_state[];
extern RenderContext field_draw_context_template;
extern GlobalState *player_actor;
extern s32 player_ship_placed;
extern s32 sky_fish_catch_busy;
extern u32 sky_fish_drawn_count;

extern void *memcpy(void *destination, const void *source, u32 size);
extern u32 game_rand(void);
extern f64 fn_802629B0(f64 y, f64 x);
extern void draw_context_init_default(RenderContext *context);
extern s32 draw_context_push(const RenderContext *context);
extern void block_copy_words(void *destination, const void *source, s32 word_count);
extern void render_texture_select_list(void *resource);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 index, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 index, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 index, f32 x, f32 y, f32 z);
extern void motion_draw_tree_with_shape(void *object, void *model, void *animation, f32 progress);
extern void motion_draw_tree_set2(void *object, void *model, f32 progress);
extern void render_matrix_pop(void);
extern void draw_context_pop(s32 index);
extern void vector_set_length(Vec3 *direction, f32 scale);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern u32 item_sell_price(s32 value);
extern s32 inventory_owned_count(s32 value);
extern void inventory_add_item(s16 value);
extern void fish_point_popup_register(void *handle);

#pragma fp_contract on

static inline f32 absolute_float(f32 value) {
    if (value < 0.0f) {
        return -value;
    }
    return value;
}

void sky_fish_single_task(Task *task) {
    Payload *payload = task->payload_24;

    if ((task->parent_08->flags_18 & 0x40) != 0 || (payload->owner_00->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }
    if (*payload->time_offset_80 == -30) {
        return;
    }
    if (player_actor == 0) {
        return;
    }
    if (task->state_19 != 0xFF && player_ship_placed == 0) {
        return;
    }

    switch (task->state_19) {
    case 0: {
        RenderContext context;

        switch (payload->motion_mode_74) {
        case 0: {
            s32 component;

            if ((event_flag_bits.flags_88 & 0x8000) == 0) {
                for (component = 0; component < 3; component += 2) {
                    f32 value = payload->motion_24.component[component];
                    f64 magnitude = value < 0.0f ? -value : value;

                    if (magnitude < lbl_803491E0 ||
                        absolute_float(payload->offset_18.component[component] + value) >
                            payload->motion_bound_30) {
                        payload->motion_24.component[component] =
                            payload->random_amplitude_5c *
                            (lbl_803491C4 * (f32)(s32)game_rand() - lbl_803491C0);
                    } else {
                        s32 angle;
                        s32 stopped;

                        payload->offset_18.component[component] += value;
                        stopped = 0;
                        if (payload->motion_24.value.x == 0.0f &&
                            payload->motion_24.value.z == 0.0f) {
                            stopped = 1;
                        }
                        if (stopped != 0) {
                            angle = 0;
                        } else {
                            angle = (s32)(lbl_803491EC *
                                          (f32)fn_802629B0(payload->motion_24.value.z,
                                                           payload->motion_24.value.x));
                        }
                        payload->rotation_38[1] = 0x4000 - angle;
                    }
                }
            }
            break;
        }
        case 1:
            memcpy(payload->rotation_38, payload->rotation_source_34, 12);
            break;
        }

        if (*payload->time_offset_80 == 0) {
            draw_context_init_default(&context);
        } else {
            block_copy_words(&context, &field_draw_context_template, 10);
            context.time_0c = lbl_803491FC * (f32)*payload->time_offset_80;
        }
        draw_context_push(&context);

        render_texture_select_list(payload->resource_08);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, payload->position_14->value.x + payload->offset_18.value.x,
                    payload->position_14->value.y + payload->offset_18.value.y,
                    payload->position_14->value.z + payload->offset_18.value.z);
        render_matrix_rotate_zyx(0, payload->rotation_38[0], payload->rotation_38[1],
                    payload->rotation_38[2]);
        render_matrix_scale(0, payload->scale_44.value.x, payload->scale_44.value.y,
                    payload->scale_44.value.z);
        if (payload->animation_10 != 0) {
            motion_draw_tree_with_shape(payload->render_object_04, payload->model_0c, payload->animation_10,
                        payload->progress_50);
        } else {
            motion_draw_tree_set2(payload->render_object_04, payload->model_0c, payload->progress_50);
        }
        sky_fish_drawn_count++;
        render_matrix_pop();
        draw_context_pop(0);

        payload->progress_50 += payload->progress_step_54;
        if (payload->progress_50 > (f32)payload->model_0c->frame_count_04 - 1.0f) {
            payload->progress_50 = 0.0f;
        }

        if (absolute_float(payload->position_14->value.x + payload->offset_18.value.x -
                           player_actor->position_38.value.x) < payload->proximity_58 &&
            absolute_float(payload->position_14->value.y + payload->offset_18.value.y -
                           player_actor->position_38.value.y) < payload->proximity_58 &&
            absolute_float(payload->position_14->value.z + payload->offset_18.value.z -
                           player_actor->position_38.value.z) < payload->proximity_58) {
            payload->countdown_68 = 30;
            task->state_19 = 1;
        }

        if (payload->signal_84 != 0 && *payload->signal_84 != 0) {
            s32 angle;
            s32 stopped;

            payload->motion_24.value.x = payload->position_14->value.x +
                                         payload->offset_18.value.x -
                                         player_actor->position_38.value.x;
            payload->motion_24.value.y = payload->position_14->value.y +
                                         payload->offset_18.value.y -
                                         player_actor->position_38.value.y;
            payload->motion_24.value.z = payload->position_14->value.z +
                                         payload->offset_18.value.z -
                                         player_actor->position_38.value.z;
            vector_set_length(&payload->motion_24, lbl_80349200);
            stopped =
                payload->motion_24.value.x == 0.0f && payload->motion_24.value.z == 0.0f;
            if (stopped != 0) {
                angle = 0;
            } else {
                angle = (s32)(lbl_803491EC * (f32)fn_802629B0(payload->motion_24.value.z,
                                                              payload->motion_24.value.x));
            }
            payload->rotation_38[1] = 0x4000 - angle;
            payload->progress_step_54 = lbl_80349204;
            payload->countdown_68 = 30;
            task->state_19 = 3;
        }
        break;
    }

    case 1: {
        u32 value;
        u32 add;
        s8 result;

        if (sky_fish_catch_busy != 0) {
            break;
        }
        sky_fish_catch_busy = 1;
        sound_effect_play(8, 5, 7);

        memcpy(&value, field_script_state + 0x17A0, 4);
        if (value < 99999999U) {
            value++;
        }
        memcpy(field_script_state + 0x17A0, &value, 4);

        memcpy(&value, field_script_state + 0x17A4, 4);
        add = item_sell_price((u16)payload->record_id_78);
        if (value + add < 99999999U) {
            value += add;
        } else {
            value = 99999999U;
        }
        memcpy(field_script_state + 0x17A4, &value, 4);

        result = (s8)inventory_owned_count((s16)payload->record_id_78);
        if (result < 99) {
            inventory_add_item((s16)payload->record_id_78);
            payload->outcome_7c = 1;
            fish_point_popup_register(payload->completion_handle_60);
        } else {
            payload->outcome_7c = 0;
        }
        task->state_19++;
        break;
    }

    case 2:
        payload->countdown_68--;
        if (30 - payload->countdown_68 == payload->trigger_frame_6c &&
            payload->signal_84 != 0) {
            *payload->signal_84 = 1;
        }
        if (payload->countdown_68 <= 0) {
            task->flags_18 |= 0x40;
        }
        if (payload->countdown_68 == 25) {
            sky_fish_catch_busy = 0;
        }
        break;

    case 3: {
        RenderContext context;

        payload->offset_18.value.x += payload->motion_24.value.x;
        payload->offset_18.value.z += payload->motion_24.value.z;
        block_copy_words(&context, &field_draw_context_template, 10);
        context.time_0c = -(f32)(30 - payload->countdown_68) / lbl_80349208;
        draw_context_push(&context);

        render_texture_select_list(payload->resource_08);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, payload->position_14->value.x + payload->offset_18.value.x,
                    payload->position_14->value.y + payload->offset_18.value.y,
                    payload->position_14->value.z + payload->offset_18.value.z);
        render_matrix_rotate_zyx(0, payload->rotation_38[0], payload->rotation_38[1],
                    payload->rotation_38[2]);
        render_matrix_scale(0, payload->scale_44.value.x, payload->scale_44.value.y,
                    payload->scale_44.value.z);
        if (payload->animation_10 != 0) {
            motion_draw_tree_with_shape(payload->render_object_04, payload->model_0c, payload->animation_10,
                        payload->progress_50);
        } else {
            motion_draw_tree_set2(payload->render_object_04, payload->model_0c, payload->progress_50);
        }
        render_matrix_pop();
        draw_context_pop(0);

        payload->progress_50 += payload->progress_step_54;
        if (payload->progress_50 > (f32)payload->model_0c->frame_count_04 - 1.0f) {
            payload->progress_50 = 0.0f;
        }
        payload->countdown_68--;
        if (payload->countdown_68 <= 0) {
            task->flags_18 |= 0x40;
        }
        break;
    }
    }
}
