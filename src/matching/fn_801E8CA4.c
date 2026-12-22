typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct FieldPuzzleControllerTaskRect {
    s16 values[8];
    s16 visible_10;
    s16 pad_12;
} FieldPuzzleControllerTaskRect;

typedef struct FieldPuzzleControllerTaskSprite {
    f32 x;
    f32 y;
    u8 pad_08[4];
    f32 scale_x;
    f32 scale_y;
    s32 index;
    void *owner;
    FieldPuzzleControllerTaskRect *rect;
} FieldPuzzleControllerTaskSprite;

typedef struct FieldPuzzleControllerTaskRecord {
    u8 pad_00[0x24];
    u32 near_24;
    u32 far_28;
    u8 pad_2C[0x4];
    u32 height_30;
    u8 pad_34[0x4];
    s32 mode_38;
    s32 flag_3C;
} FieldPuzzleControllerTaskRecord;

typedef struct FieldPuzzleControllerTaskResource {
    void *header_00;
    u8 pad_04[0x4];
    u8 data_08[1];
} FieldPuzzleControllerTaskResource;

typedef struct FieldPuzzleControllerTaskConfig {
    u8 pad_00[0x10];
    FieldPuzzleControllerTaskRecord *record_10;
    FieldPuzzleControllerTaskResource **resources_14;
    u8 pad_18[0x4];
    s32 *params_1C;
    void *owner_20;
} FieldPuzzleControllerTaskConfig;

typedef struct FieldPuzzleControllerTaskModel {
    u8 pad_00[0x4];
    void *data_04;
} FieldPuzzleControllerTaskModel;

typedef struct FieldPuzzleControllerTaskLink {
    u8 pad_00[0x4];
    s32 value_04;
} FieldPuzzleControllerTaskLink;

typedef struct FieldPuzzleControllerTaskState {
    u8 pad_00[0x4];
    s32 field_04;
    u8 pad_08[0x30];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    s32 rot_44;
    s32 rot_48;
    s32 rot_4C;
    f32 scale_50;
    f32 scale_54;
    f32 scale_58;
    u8 pad_5C[0x18];
    s16 field_74;
    u8 pad_76[0x3E];
    f32 speed_B4;
    f32 speed_B8;
    f32 speed_BC;
    u8 pad_C0[0x24];
    void *data_E4;
    FieldPuzzleControllerTaskLink *link_E8;
    s32 param_EC;
    u8 pad_F0[0x10];
    FieldPuzzleControllerTaskModel *model_100;
    u8 pad_104[0x60];
    f32 height_164;
    s16 phase_168;
    u8 pad_16A[0x2];
    s16 flag_16C;
    u8 pad_16E[0x2];
    u16 level_170;
    s16 field_172;
    u8 pad_174[0x2];
    u16 group_176;
    u8 pad_178[0x18];
    f32 radius_190;
    u8 pad_194[0x34];
    FieldPuzzleControllerTaskConfig *config_1C8;
    u8 pad_1CC[0x20];
    s8 stage_1EC;
    s8 timer_1ED;
    u8 pad_1EE[0xE];
    s16 count_1FC;
    u8 pad_1FE[0x4];
    s16 field_202;
    u8 pad_204[0x4];
    s16 field_208;
    s16 field_20A;
    u8 pad_20C[0x4];
    s32 frame_210;
    u8 pad_214[0xA];
    u8 sound_a_21E;
    u8 sound_b_21F;
    u8 pad_220[0xC];
    s16 field_22C;
    s16 field_22E;
    s16 field_230;
    u16 id_232;
    u8 pad_234[0x8];
    s32 sound_a_23C;
    s32 sound_b_240;
    u8 pad_244[0x8];
    Vec3 home_24C;
} FieldPuzzleControllerTaskState;

typedef struct FieldPuzzleControllerTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    FieldPuzzleControllerTaskState *state_24;
} FieldPuzzleControllerTaskTask;

typedef struct FieldPuzzleControllerTaskSystem {
    u8 pad_00[0x48];
    u32 flags_48;
    u8 pad_4C[0x34];
    u32 flags_80;
    u8 pad_84[0xDC];
    u32 flags_160;
} FieldPuzzleControllerTaskSystem;

typedef struct FieldPuzzleControllerTaskGlobal {
    u8 pad_00[0x8];
    u32 flags_08;
} FieldPuzzleControllerTaskGlobal;


extern FieldPuzzleControllerTaskSystem event_flag_bits;
/*
 * Translation-unit statics at field_puzzle_statics (addressed through the .bss section base).
 * The Vec3s at +0x24/+0x30 of the 0x3C block are used only by field_puzzle_marker_task / field_puzzle_pointer_task.
 */
static Vec3 s_tint;
static Vec3 s_camera_previous;
static Vec3 s_camera_current;
extern Vec3 camera_view[2];
extern FieldPuzzleControllerTaskGlobal *pad_record_table[];
extern FieldPuzzleControllerTaskRect puzzle_gauge_rect;
extern FieldPuzzleControllerTaskState *player_actor;
extern s32 player_script_held;
extern s32 encounter_gate;
extern s32 field_puzzle_mode;
extern s32 field_puzzle_steer_speed;
extern FieldPuzzleControllerTaskTask *field_puzzle_pointer;
extern s16 field_puzzle_a_presses;
extern s32 lbl_8034778C;
extern s32 field_puzzle_search_held;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_marker_grown;
extern s32 field_puzzle_miss_timer;

extern s32 player_variant_index(void);
extern void actor_script_state_create(FieldPuzzleControllerTaskTask *task);
extern void player_action_gate_set(s32 value);
extern void texture_cache_register_list(void *data);
extern void object_param_block_set_defaults(s32 value, FieldPuzzleControllerTaskState *state);
extern FieldPuzzleControllerTaskTask *route_actor_task_spawn(FieldPuzzleControllerTaskTask *task, void (*callback)(FieldPuzzleControllerTaskTask *));
extern void actor_record_motion_restart(FieldPuzzleControllerTaskState *state, u16 level);
extern f32 route_table_value_fraction_twin(FieldPuzzleControllerTaskState *state, s32 kind);
extern s32 route_parameter_count_at_least(FieldPuzzleControllerTaskState *state, s32 kind);
extern void field_puzzle_pointer_task(FieldPuzzleControllerTaskTask *task);
extern void field_puzzle_marker_task(FieldPuzzleControllerTaskTask *task);
extern void field_puzzle_part_face_and_pulse(FieldPuzzleControllerTaskTask *task);
extern void field_puzzle_falling_particle_step(FieldPuzzleControllerTaskTask *task);
extern void script_actor_step(FieldPuzzleControllerTaskState *state);
extern f32 geometry_points_distance(const Vec3 *first, const Vec3 *second);
extern void field_puzzle_part_bob_and_fade(FieldPuzzleControllerTaskTask *task);
extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void field_puzzle_proximity_sounds(FieldPuzzleControllerTaskState *state, s32 distance);
extern void sound_request_stop_by_id(s32 handle);
extern void route_object_message_transition(FieldPuzzleControllerTaskState *state);
extern void camera_free_look_publish(Vec2 *value, s32 arg);
extern void texture_cache_release_list(FieldPuzzleControllerTaskModel *model, s32 arg);
extern void actor_script_state_free(FieldPuzzleControllerTaskState *state);
extern void route_task_release(FieldPuzzleControllerTaskTask *task);

static inline void fn_801E8CA4_apply_level(FieldPuzzleControllerTaskState *state, u16 level)
{
    if (state != 0) {
        state->level_170 = level;
        actor_record_motion_restart(state, state->level_170);
    }
}

static inline void fn_801E8CA4_stop_sounds(FieldPuzzleControllerTaskState *state)
{
    if (state->sound_a_21E != 0) {
        sound_request_stop_by_id(state->sound_a_23C);
        state->sound_a_21E = 0;
    }
    if (state->sound_b_21F != 0) {
        sound_request_stop_by_id(state->sound_b_240);
        state->sound_b_21F = 0;
    }
}

static inline void fn_801E8CA4_draw_gauge(FieldPuzzleControllerTaskState *state, s16 matched, u32 limit)
{
    FieldPuzzleControllerTaskSprite sprite;
    FieldPuzzleControllerTaskRect rect;
    f32 depth;
    s32 hidden;

    depth = 0.0f / (f32)limit;
    rect = puzzle_gauge_rect;
    if (field_puzzle_miss_timer == 0) {
        sprite.index = state->frame_210 += 0x16C;
    } else {
        sprite.index = state->frame_210;
    }
    sprite.owner = state->config_1C8->owner_20;
    sprite.scale_y = sprite.scale_x = 0.5f;
    sprite.x = 320.0f;
    sprite.y = 240.0f;
    sprite.rect = &rect;
    hidden = !matched || field_puzzle_miss_timer != 0 ? 1 : 0;
    sprite.rect->visible_10 = !hidden;
    sprite_draw_record(&sprite, 0, 0x21, screen_depth_map_range(-1.0799999f + depth));
}

/*
 * Matching-only layout aid: GC/1.3.2 lays out .bss statics in first-use order, so this
 * accessor (dropped by the function selector) references them in retail order.
 */
Vec3 *fn_801E8CA4_statics(s32 index)
{
    if (index == 0) {
        return &s_tint;
    }
    if (index == 1) {
        return &s_camera_previous;
    }
    return &s_camera_current;
}

void field_puzzle_controller_task(FieldPuzzleControllerTaskTask *task)
{
    FieldPuzzleControllerTaskState *state;
    FieldPuzzleControllerTaskTask *child;
    FieldPuzzleControllerTaskState *route;
    s32 blocked;
    f32 distance;
    s16 matched;
    s32 *params;
    s32 i;

    blocked = player_variant_index();
    state = task->state_24;
    switch (task->state_19) {
    case 0:
        actor_script_state_create(task);
        field_puzzle_alert_state = 0;
        field_puzzle_miss_timer = 0;
        s_camera_previous.x = s_camera_previous.y = s_camera_previous.z = 0.0f;
        s_tint.x = s_tint.y = s_tint.z = 1.0f;
        field_puzzle_marker_grown = 0;
        state->timer_1ED = 0;
        state->stage_1EC = 0;
        state->field_208 = 0;
        field_puzzle_search_held = 0;
        lbl_8034778C = 0;
        player_action_gate_set(0);
        field_puzzle_mode = state->config_1C8->record_10->mode_38;
        field_puzzle_a_presses = 0;
        state->id_232 = state->config_1C8->record_10->flag_3C - 0xAF0;
        state->speed_B8 = 0.5f;
        state->phase_168 = 0;
        state->count_1FC = 0;
        field_puzzle_steer_speed = 300;
        {
            u32 flag = state->config_1C8->record_10->flag_3C;
            u32 set = ((u32 *)&event_flag_bits)[flag >> 5] & (1 << (flag & 0x1F));
            set = set != 0;
            if (set) {
                task->state_19 = 8;
            } else {
                task->state_19 = 1;
            }
        }
        break;
    case 1:
        if (state->model_100 != 0) {
            texture_cache_register_list(state->model_100);
        }
        if (state->config_1C8->owner_20 != 0) {
            texture_cache_register_list(state->config_1C8->owner_20);
        }
        state->home_24C.x = state->x_38;
        state->home_24C.y = state->y_3C;
        state->home_24C.z = state->z_40;
        params = state->config_1C8->params_1C;
        state->param_EC = params[0] > 1 ? params[2] : 0;
        object_param_block_set_defaults(0, state);
        state->field_74 = 0;
        state->field_04 = 0;
        task->state_19 = 5;
        state->phase_168 = 0;
        field_puzzle_pointer = route_actor_task_spawn(task, field_puzzle_pointer_task);
        field_puzzle_pointer->state_24->data_E4 = state->config_1C8->resources_14[2]->header_00;
        field_puzzle_pointer->state_24->model_100 =
            (FieldPuzzleControllerTaskModel *)state->config_1C8->resources_14[2]->data_08;
        field_puzzle_pointer->state_24->config_1C8 = state->config_1C8;
        route = field_puzzle_pointer->state_24;
        if (route != 0 && route->level_170 != 10) {
            fn_801E8CA4_apply_level(route, 10);
        }
        texture_cache_register_list(field_puzzle_pointer->state_24->model_100);
        field_puzzle_pointer->state_24->x_38 = state->x_38;
        field_puzzle_pointer->state_24->y_3C = state->y_3C;
        field_puzzle_pointer->state_24->z_40 = state->z_40;
        field_puzzle_pointer->state_24->rot_44 = state->rot_44;
        field_puzzle_pointer->state_24->rot_48 = state->rot_48;
        field_puzzle_pointer->state_24->rot_4C = state->rot_4C;
        field_puzzle_pointer->state_24->flag_16C = 1;
        field_puzzle_pointer->state_24->phase_168 = 1;
        field_puzzle_pointer->state_24->stage_1EC = 0;
        field_puzzle_pointer->state_24->radius_190 = route_table_value_fraction_twin(state, 0xC);
        route = field_puzzle_pointer->state_24;
        if (route != 0) {
            f32 height = 0.0f;

            if (route_parameter_count_at_least(route, 0xF) != 0) {
                f32 raw;

                raw = (f32)route->config_1C8->record_10->height_30;
                height = raw *= 0.03f;
            }
            route->height_164 = height;
            route->field_172 = 0xB;
        }
        route = field_puzzle_pointer->state_24;
        route->home_24C.x = state->x_38;
        route->home_24C.y = state->y_3C;
        route->home_24C.z = state->z_40;
        field_puzzle_pointer->state_24->field_22C = 0;
        field_puzzle_pointer->state_24->field_22E = 0;
        field_puzzle_pointer->state_24->field_230 = 0;
        field_puzzle_pointer->state_24->id_232 = state->config_1C8->record_10->flag_3C - 0xAF0;
        field_puzzle_pointer->state_24->group_176 = state->group_176;
        if ((event_flag_bits.flags_48 & 0x10) != 0) {
            child = route_actor_task_spawn(task, field_puzzle_marker_task);
            child->state_24->data_E4 = state->config_1C8->resources_14[3]->header_00;
            child->state_24->model_100 =
                (FieldPuzzleControllerTaskModel *)state->config_1C8->resources_14[3]->data_08;
            child->state_24->config_1C8 = state->config_1C8;
            texture_cache_register_list(child->state_24->model_100);
            route = child->state_24;
            if (route != 0 && route->level_170 != 0xE) {
                fn_801E8CA4_apply_level(route, 0xE);
            }
            child->state_24->speed_B4 = 0.0f;
            child->state_24->speed_B8 = 0.0f;
            child->state_24->speed_BC = 0.0f;
            child->state_24->flag_16C = 1;
            child->state_24->phase_168 = 2;
            child->state_24->radius_190 = 1.0f;
            child->state_24->group_176 = state->group_176;
            route = child->state_24;
            route->home_24C.x = state->x_38;
            route->home_24C.y = state->y_3C;
            route->home_24C.z = state->z_40;
            child->state_24->field_202 = 0;
            state->field_20A = child->state_24->link_E8->value_04;
            child->state_24->id_232 = state->config_1C8->record_10->flag_3C - 0xAF0;
        }
        state->frame_210 = 0;
        for (i = 0; i < 4; i++) {
            f32 scale;

            child = route_actor_task_spawn(task, field_puzzle_part_face_and_pulse);
            child->state_24->data_E4 = state->config_1C8->resources_14[4]->header_00;
            child->state_24->model_100 =
                (FieldPuzzleControllerTaskModel *)state->config_1C8->resources_14[4]->data_08;
            child->state_24->config_1C8 = state->config_1C8;
            params = state->config_1C8->params_1C;
            child->state_24->param_EC = params[0] > 3 ? params[4] : 0;
            texture_cache_register_list(child->state_24->model_100);
            scale = 0.4f * (f32)i + 0.5f;
            child->state_24->scale_58 = scale;
            child->state_24->scale_54 = scale;
            child->state_24->scale_50 = scale;
            child->state_24->phase_168 = i * -5;
            child->state_24->group_176 = state->group_176;
            child->state_24->field_20A = 0;
            route = child->state_24;
            route->home_24C.x = state->x_38;
            route->home_24C.y = state->y_3C;
            route->home_24C.z = state->z_40;
            child->state_24->id_232 = state->config_1C8->record_10->flag_3C - 0xAF0;
        }
        for (i = 0; i < 0x1E; i++) {
            child = route_actor_task_spawn(task, field_puzzle_falling_particle_step);
            child->state_24->data_E4 = state->config_1C8->resources_14[4]->header_00;
            child->state_24->model_100 =
                (FieldPuzzleControllerTaskModel *)state->config_1C8->resources_14[4]->data_08;
            child->state_24->config_1C8 = state->config_1C8;
            params = state->config_1C8->params_1C;
            child->state_24->param_EC = params[0] > 3 ? params[4] : 0;
            texture_cache_register_list(child->state_24->model_100);
            child->state_24->phase_168 = 0;
            child->state_24->level_170 = 0;
            child->state_24->field_172 = 0;
            child->state_24->group_176 = state->group_176;
            route = child->state_24;
            route->home_24C.x = state->x_38;
            route->home_24C.y = state->y_3C;
            route->home_24C.z = state->z_40;
            child->state_24->id_232 = state->config_1C8->record_10->flag_3C - 0xAF0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        script_actor_step(state);
        {
            Vec3 leader;
            Vec3 home;

            leader.x = player_actor->x_38;
            leader.y = player_actor->y_3C;
            leader.z = player_actor->z_40;
            home.x = state->home_24C.x;
            home.y = state->home_24C.y;
            home.z = state->home_24C.z;
            distance = geometry_points_distance(&leader, &home);
        }
        if (field_puzzle_mode != 2) {
            s_camera_previous.x = s_camera_current.x;
            s_camera_previous.y = s_camera_current.y;
            s_camera_previous.z = s_camera_current.z;
            s_camera_current.x = camera_view[0].x;
            s_camera_current.y = camera_view[0].y;
            s_camera_current.z = camera_view[0].z;
            if (blocked == 0 && encounter_gate == 1 && s_camera_previous.x == s_camera_current.x &&
                s_camera_previous.y == s_camera_current.y && s_camera_previous.z == s_camera_current.z &&
                (event_flag_bits.flags_48 & 0x10) != 0) {
                field_puzzle_search_held = 1;
                if (state->count_1FC++ >= 0xF) {
                    field_puzzle_part_bob_and_fade(task);
                    if (distance < (f32)state->config_1C8->record_10->near_24 &&
                        state->stage_1EC == 0) {
                        matched = 0;
                        if (field_puzzle_alert_state == 8) {
                            matched = 1;
                        }
                        fn_801E8CA4_draw_gauge(state, matched, state->config_1C8->record_10->near_24);
                        if (state->phase_168 == 0) {
                            field_puzzle_alert_state = 0;
                        }
                    }
                    state->count_1FC = 0xF;
                }
            } else {
                field_puzzle_search_held = 0;
                field_puzzle_alert_state = 0;
                state->speed_B8 = 0.5f;
                state->phase_168 = 0;
                state->count_1FC = 0;
                field_puzzle_marker_grown = 0;
                field_puzzle_steer_speed = 300;
            }
        } else {
            field_puzzle_search_held = 1;
            if (field_puzzle_a_presses >= 1) {
                field_puzzle_part_bob_and_fade(task);
            }
            if (state->stage_1EC == 0) {
                matched = 0;
                if (field_puzzle_alert_state == 8) {
                    matched = 1;
                }
                if (field_puzzle_a_presses == 1) {
                    fn_801E8CA4_draw_gauge(state, matched, state->config_1C8->record_10->near_24);
                }
                if (state->phase_168 == 0) {
                    field_puzzle_alert_state = 0;
                }
            }
        }
        if (state->timer_1ED++ >= 0x2D) {
            if ((state->stage_1EC < 3 &&
                 ((event_flag_bits.flags_80 & 1) == 0 || state->id_232 == 0x11) &&
                 (event_flag_bits.flags_160 & 0x80000000) == 0 &&
                 (event_flag_bits.flags_48 & 0x10) != 0 && player_script_held == 0 &&
                 distance <= (f32)state->config_1C8->record_10->far_28 && blocked == 0) ||
                (field_puzzle_mode != 0 && distance <= (f32)state->config_1C8->record_10->far_28)) {
                field_puzzle_proximity_sounds(state, (s32)distance);
            } else {
                fn_801E8CA4_stop_sounds(state);
            }
            state->timer_1ED = 0x2D;
        }
        if (distance < (f32)state->config_1C8->record_10->near_24 || field_puzzle_mode == 2) {
            route_object_message_transition(state);
            player_action_gate_set(state->stage_1EC);
        }
        if (state->stage_1EC == 5) {
            u32 flag;

            task->state_19 = 0xFF;
            flag = state->config_1C8->record_10->flag_3C;
            ((u32 *)&event_flag_bits)[flag >> 5] |= 1 << (flag & 0x1F);
        }
        if (field_puzzle_mode == 2 && (pad_record_table[0]->flags_08 & 0x100) != 0 && field_puzzle_a_presses < 2) {
            field_puzzle_a_presses++;
        }
        break;
    case 7:
    case 0xFF:
        {
            Vec2 zero;

            field_puzzle_alert_state = 0;
            state->stage_1EC = 0;
            zero.x = zero.y = 0.0f;
            camera_free_look_publish(&zero, 0);
        }
        player_action_gate_set(0);
        field_puzzle_miss_timer = 0;
        s_tint.x = s_tint.y = s_tint.z = 1.0f;
        if (state->model_100 != 0 && state->model_100->data_04 != 0) {
            texture_cache_release_list(state->model_100, 0);
        }
        fn_801E8CA4_stop_sounds(state);
    case 8:
        actor_script_state_free(state);
        route_task_release(task);
        break;
    case 0xFE:
        break;
    }
}
