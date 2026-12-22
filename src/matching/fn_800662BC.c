typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct BattleState {
    s8 id_00;
    u8 pad_01[3];
    s8 group_04;
    u8 pad_05;
    s16 mode_06;
    s16 submode_08;
    u8 pad_0A[8];
    s16 state_12;
    u8 pad_14[0xD0];
    s16 anim_E4;
    s16 anim_E6;
    s16 anim_E8;
    u8 pad_EA[2];
    s32 flags_EC;
    s32 flags_F0;
    u8 pad_F4[0x28];
    f32 current_11C;
    f32 target_120;
    f32 step_124;
    u8 pad_128[0xC];
    s32 done_134;
    s16 timer_138;
} BattleState;

typedef struct Resource {
    u8 pad_00[0x30];
    void *data_30;
} Resource;

typedef struct Actor {
    u8 pad_00[0x10];
    Resource *resource_10;
    u8 pad_14[0x18];
    s32 angle_2C;
    u8 pad_30[0x1C];
    BattleState *state_4C;
} Actor;

typedef struct Object {
    u8 pad_00[0x24];
    Actor *actor_24;
} Object;

typedef struct Camera {
    u8 pad_00[0x08];
    Vec3 rotation_08;
    u8 pad_14[0x0C];
    f32 value_20;
    Vec3 target_24;
    u8 pad_30[4];
    f32 speed_34;
    u8 pad_38[4];
    Vec3 rate_3C;
    u8 pad_48[0x28];
    s32 angle_70;
    u8 pad_74[4];
    f32 spin_78;
    s32 flags_7C;
    u8 pad_80[2];
    s16 lock_82;
    u8 pad_84[4];
    s16 phase_88;
    u8 pad_8A[4];
    s16 command_8E;
    s16 target_90;
    u8 pad_92[2];
    s16 view_94;
} Camera;

typedef struct GroupInfo {
    u8 pad_0[8];
    s8 flag_8;
    u8 pad_9[7];
} GroupInfo;

extern Camera *battle_cut_record;
extern void *battle_debug_root;
extern u32 battle_debug_flags;
extern GroupInfo battle_slots[];
extern struct { u8 pad_00[0x68]; u32 busy_68; } battle_state;

extern s32 battle_actor_id_is_current(s32 id);
extern Object *battle_character_find_by_id_or_first(s8 index);
extern s32 battle_registry_resources_loaded(void);
extern void battle_wait_fallback_hook_empty(void);
extern void battle_character_seed_motion_scalars(Object *object);
extern s32 battle_scene_node_transfer_to_target(Object *other, Object *object);
extern double fn_8026216C(double value);
extern s8 battle_actor_choose_record_for_motion(Object *object, s32 kind, s16 *slot, s32 value);
extern void battle_actor_start_motion(Object *object, s16 slot);
extern void battle_character_start_action_motion(Object *object, s32 kind, s32 value);
extern void battle_character_restart_looping_motion(Object *object);
extern s32 battle_actor_pending_bit31_done(Object *object);
extern s32 float_step_toward_limit(f32 *current, f32 limit, f32 delta);
extern s16 battle_record_find_entry_30032(Object *object, void *data);
extern void battle_match_set_group_filter(u16 mode);
extern void battle_match_dispatch_entry_table(Object *object, void *data);
extern void battle_cut_camera_sync_yaw(Object *object, Object *other);
extern s8 battle_actor_move_finished(Object *object);
extern s8 battle_mode_result_code(void);
extern void battle_cut_draw_character(Object *object, s16 anim);
extern s32 battle_resources_ready(void);
extern double __fabs(double value);

void battle_cut_lead_task(Object *object)
{
    BattleState *state;
    s32 eligible;
    Actor *other_actor;
    Object *other;
    Actor *actor;
    BattleState *other_state;
    s32 in_range;
    s32 reached;
    s8 ready;
    s8 result;
    s16 slot;
    s16 steps;
    f32 distance;
    f32 step;
    f32 target;
    f32 current;
    f32 new_angle;
    f32 old_angle;
    f32 angle;

    actor = object->actor_24;
    state = actor->state_4C;
    eligible = 0;
    if (battle_actor_id_is_current(state->id_00)) {
        eligible = 1;
    }
    other = battle_character_find_by_id_or_first((s8)battle_cut_record->target_90);
    other_actor = other->actor_24;
    other_state = other_actor->state_4C;

    switch (state->state_12) {
    case 0:
        state->flags_F0 &= ~0x10000000;
        state->flags_F0 &= ~0x40;
        if (eligible && battle_state.busy_68 == 0) {
            if (battle_registry_resources_loaded()) {
                state->state_12 = 1;
            } else {
                battle_wait_fallback_hook_empty();
                break;
            }
        } else {
            state->state_12 = 1;
        }
        /* fall through */
    case 1:
        if (!(other_state->flags_F0 & 0x02000000)) {
            state->group_04 = other_state->group_04;
            switch (state->mode_06) {
            case 4:
            case 5:
            case 8:
                in_range = 1;
                break;
            default:
                in_range = 0;
                break;
            }
            if (in_range && battle_debug_root == 0) {
                if (battle_slots[other_state->group_04].flag_8) {
                    battle_cut_record->flags_7C |= 0x80000000;
                } else {
                    battle_cut_record->flags_7C &= ~0x80000000;
                }
            }
            state->state_12 = 2;
        }
        break;

    case 2:
        ready = 0;
        if (other_state->flags_F0 & 0x40) {
            switch (state->mode_06) {
            case 11:
            case 12:
            case 32:
                if (other_state->timer_138 == 0) {
                    ready = 1;
                }
                break;
            case 15:
                if (!(other_state->flags_EC & 0x20000000)) {
                    ready = 1;
                }
                break;
            default:
                ready = 1;
                break;
            }
        }
        if (ready != 1) {
            break;
        }
        battle_cut_record->angle_70 = actor->angle_2C;
        battle_character_seed_motion_scalars(object);
        if (battle_scene_node_transfer_to_target(other, object)) {
            step = state->step_124;
            target = state->target_120;
            current = state->current_11C;
            if (step > 0.0f) {
                distance = target - current;
            } else {
                distance = current - target;
            }
            steps = (f32)fn_8026216C(distance / (f32)__fabs(step));
            if (steps > 0) {
                battle_cut_record->spin_78 = battle_cut_record->target_24.y / (f32)steps;
            } else {
                battle_cut_record->spin_78 = 0.0f;
            }
            switch (battle_actor_choose_record_for_motion(object, 3, &slot, -1)) {
            case 2:
                battle_actor_start_motion(object, slot);
                state->state_12 = 6;
                break;
            case 1:
                battle_character_start_action_motion(object, 3, -1);
                /* fall through */
            default:
                state->state_12 = 3;
                break;
            }
        } else {
            switch (state->mode_06) {
            case 2:
            case 11:
            case 13:
            case 16:
            case 32:
                new_angle = (360.0f / 65536.0f) * (f32)actor->angle_2C;
                old_angle = (360.0f / 65536.0f) * (f32)battle_cut_record->angle_70;
                if (new_angle > old_angle) {
                    battle_cut_record->target_24.y -= new_angle - old_angle;
                    while (battle_cut_record->target_24.y < 0.0f) {
                        battle_cut_record->target_24.y += 360.0f;
                    }
                } else {
                    battle_cut_record->target_24.y += old_angle - new_angle;
                    while (battle_cut_record->target_24.y > 360.0f) {
                        battle_cut_record->target_24.y -= 360.0f;
                    }
                }
                break;
            }
            switch (state->mode_06) {
            case 4:
            case 5:
            case 8:
                in_range = 1;
                break;
            default:
                in_range = 0;
                break;
            }
            if (in_range) {
                angle = battle_cut_record->target_24.y;
                if (0.0f <= angle && angle < 270.0f) {
                    battle_cut_record->speed_34 = 90.0f + angle;
                } else if (270.0f <= angle && angle <= 360.0f) {
                    battle_cut_record->speed_34 = angle - 270.0f;
                } else {
                    while (battle_cut_record->target_24.y > 360.0f) {
                        battle_cut_record->target_24.y -= 360.0f;
                    }
                    while (battle_cut_record->target_24.y < 0.0f) {
                        battle_cut_record->target_24.y += 360.0f;
                    }
                    angle = battle_cut_record->target_24.y;
                    if (0.0f <= angle && angle < 270.0f) {
                        battle_cut_record->speed_34 = 90.0f + angle;
                    } else if (270.0f <= angle && angle <= 360.0f) {
                        battle_cut_record->speed_34 = angle - 270.0f;
                    }
                }
                state->state_12 = 4;
                break;
            }
            switch (state->mode_06) {
            case 26:
            case 27:
            case 28:
                in_range = 1;
                break;
            default:
                in_range = 0;
                break;
            }
            if (!in_range) {
                if (state->mode_06 != 2 || battle_cut_record->command_8E == -1) {
                    result = battle_actor_choose_record_for_motion(object, state->mode_06, &slot, state->submode_08);
                } else {
                    result = battle_actor_choose_record_for_motion(object, 0x1D, &slot, battle_cut_record->command_8E);
                }
            } else {
                result = 1;
            }
            switch (result) {
            case 2:
                battle_actor_start_motion(object, slot);
                state->state_12 = 7;
                break;
            default:
                if (state->mode_06 != 2 || battle_cut_record->command_8E != -1) {
                    battle_character_restart_looping_motion(object);
                    switch (state->mode_06) {
                    case 26:
                    case 27:
                    case 28:
                        in_range = 1;
                        break;
                    default:
                        in_range = 0;
                        break;
                    }
                    if (in_range == 1) {
                        battle_cut_record->rotation_08.x = 0.0f;
                        battle_cut_record->target_24.x = 0.0f;
                        battle_cut_record->rate_3C.x = 0.0f;
                        battle_cut_record->rotation_08.y = 0.0f;
                        battle_cut_record->target_24.y = 0.0f;
                        battle_cut_record->rate_3C.y = 0.0f;
                        battle_cut_record->rotation_08.z = 0.0f;
                        battle_cut_record->target_24.z = 0.0f;
                        battle_cut_record->rate_3C.z = 0.0f;
                        battle_cut_record->value_20 = 0.0f;
                    }
                }
                state->state_12 = 9;
                break;
            }
        }
        if (state->mode_06 != 12) {
            break;
        }
        battle_character_restart_looping_motion(object);
        state->state_12 = 9;
        /* retail branches over cases 6, 3, 4, 5 and 7 into case 9 */
        goto load_timer;

    case 6:
        if (battle_actor_pending_bit31_done(object)) {
            battle_character_start_action_motion(object, 3, -1);
            state->state_12 = 3;
        }
        break;

    case 3:
        reached = float_step_toward_limit(&state->current_11C, state->target_120, state->step_124);
        if (battle_cut_record->spin_78 != 0.0f) {
            float_step_toward_limit(&battle_cut_record->target_24.y, 0.0f, -battle_cut_record->spin_78);
        }
        if (reached == 1) {
            actor->angle_2C = (s32)((65536.0f / 360.0f) * state->target_120);
            battle_cut_record->target_24.y = 0.0f;
            switch (state->mode_06) {
            case 4:
            case 5:
            case 8:
                in_range = 1;
                break;
            default:
                in_range = 0;
                break;
            }
            if (in_range) {
                battle_cut_record->speed_34 = 90.0f;
                state->state_12 = 4;
                break;
            }
            switch (battle_actor_choose_record_for_motion(object, state->mode_06, &slot, state->submode_08)) {
            case 2:
                battle_actor_start_motion(object, slot);
                state->state_12 = 7;
                break;
            case 1:
                battle_character_restart_looping_motion(object);
                /* fall through */
            default:
                state->state_12 = 9;
                break;
            }
        } else {
            actor->angle_2C = (s32)((65536.0f / 360.0f) * state->current_11C);
        }
        break;

    case 4:
        if (battle_cut_record->speed_34 <= 0.0f) {
            battle_cut_record->speed_34 = 360.0f;
        }
        angle = battle_cut_record->target_24.y;
        if (0.0f <= angle && angle < 270.0f) {
            battle_cut_record->target_24.y = angle - battle_cut_record->speed_34 / 10.0f;
            if (battle_cut_record->target_24.y <= 0.0f) {
                battle_cut_record->target_24.y += 360.0f;
            }
        } else {
            battle_cut_record->target_24.y -= battle_cut_record->speed_34 / 10.0f;
            if (battle_cut_record->target_24.y <= 270.0f) {
                battle_cut_record->target_24.y = 270.0f;
                state->state_12 = 5;
            }
        }
        break;

    case 5:
        battle_cut_record->rate_3C.y += 9.0f;
        if (battle_cut_record->rate_3C.y >= 90.0f) {
            battle_cut_record->rate_3C.y = 90.0f;
            result = battle_actor_choose_record_for_motion(object, state->mode_06, &slot, state->submode_08);
            battle_cut_record->phase_88 = 4;
            switch (result) {
            case 2:
                battle_actor_start_motion(object, slot);
                state->state_12 = 7;
                break;
            case 1:
                battle_character_restart_looping_motion(object);
                /* fall through */
            default:
                state->state_12 = 9;
                break;
            }
        }
        break;

    case 7:
        if (battle_actor_pending_bit31_done(object)) {
            battle_character_restart_looping_motion(object);
            state->state_12 = 9;
        }
        break;

    case 9:
    load_timer:
        state->timer_138 = other_state->timer_138;
        state->timer_138 = battle_record_find_entry_30032(object, object->actor_24->resource_10->data_30);
        state->state_12 = 10;
        /* fall through */
    case 10:
        if (state->timer_138 != 0) {
            state->timer_138--;
            break;
        }
        state->state_12 = 11;
        /* fall through */
    case 11:
        state->flags_F0 |= 0x10000000;
        state->state_12 = 12;
        switch (state->mode_06) {
        case 12:
            actor->angle_2C = other_actor->angle_2C;
            break;
        case 6:
        case 19:
            battle_cut_record->speed_34 = battle_cut_record->target_24.y / 5.0f;
            break;
        }
        if (!(battle_cut_record->flags_7C & 0x80000000) && battle_cut_record->view_94 >= 9 &&
            battle_cut_record->view_94 <= 14) {
            battle_match_set_group_filter(5);
        }
        battle_match_dispatch_entry_table(object, object->actor_24->resource_10->data_30);
        battle_match_set_group_filter(0);
        /* fall through */
    case 12:
        if (state->flags_EC & 0x80000000) {
            state->flags_EC &= ~0x80000000;
            battle_character_restart_looping_motion(object);
        }
        if (battle_cut_record->lock_82 != -1) {
            break;
        }
        switch (state->mode_06) {
        case 6:
        case 19:
            battle_cut_record->target_24.y -= battle_cut_record->speed_34;
            if (battle_cut_record->target_24.y <= 0.0f) {
                battle_cut_record->target_24.y = 0.0f;
            }
            break;
        case 2:
            if (battle_cut_record->command_8E == 4) {
                actor->angle_2C = other_actor->angle_2C;
                battle_cut_record->target_24.y = 0.0f;
            }
            break;
        default:
            battle_cut_camera_sync_yaw(object, other);
            break;
        }
        result = battle_actor_move_finished(object);
        if (result != 0 && state->mode_06 == 12) {
            battle_cut_record->flags_7C |= 0x20000000;
        }
        switch (result) {
        case 2:
            if (battle_cut_record->command_8E == -1) {
                result = battle_actor_choose_record_for_motion(object, 2, &slot, -1);
            } else {
                result = battle_actor_choose_record_for_motion(object, 0x1D, &slot, battle_cut_record->command_8E);
            }
            switch (result) {
            case 1:
            case 2:
                if (battle_cut_record->command_8E == -1) {
                    battle_character_start_action_motion(object, 2, -1);
                } else {
                    battle_character_start_action_motion(object, 0x1D, battle_cut_record->command_8E);
                }
                state->state_12 = 13;
                break;
            default:
                state->state_12 = 17;
                break;
            }
            break;
        case 1:
            state->state_12 = 17;
            break;
        }
        break;

    case 13:
    case 17:
        if (!(state->flags_EC & 0x80000)) {
            if (state->flags_F0 & 0x4000) {
                state->flags_F0 &= ~0x4000;
            }
        } else {
            state->flags_EC &= ~0x80000;
        }
        if (!(state->flags_EC & 0x40000)) {
            if (battle_mode_result_code() != 5) {
                state->done_134 = 1;
                switch (state->mode_06) {
                case 4:
                case 5:
                case 8:
                case 16:
                    in_range = 1;
                    break;
                default:
                    in_range = 0;
                    break;
                }
                if (in_range) {
                    if (state->state_12 == 13) {
                        state->state_12 = 15;
                    } else {
                        state->state_12 = 16;
                    }
                } else {
                    state->state_12 = 14;
                }
            } else {
                state->state_12 = 14;
            }
        } else {
            state->flags_EC |= 0x10;
            state->state_12 = 16;
        }
        break;

    case 16:
        if (battle_cut_record->command_8E == -1) {
            result = battle_actor_choose_record_for_motion(object, 2, &slot, -1);
        } else {
            result = battle_actor_choose_record_for_motion(object, 0x1D, &slot, battle_cut_record->command_8E);
        }
        if (result) {
            battle_actor_start_motion(object, slot);
            state->state_12 = 8;
        } else {
            state->state_12 = 14;
        }
        break;

    case 8:
        if (battle_actor_pending_bit31_done(object)) {
            if (battle_cut_record->command_8E == -1) {
                battle_character_start_action_motion(object, 2, -1);
            } else {
                battle_character_start_action_motion(object, 0x1D, battle_cut_record->command_8E);
            }
            state->state_12 = 15;
        }
        break;

    case 14:
    case 15:
        state->flags_EC |= 0x20000;
        break;
    }

    switch (state->state_12) {
    case 0:
        battle_cut_draw_character(object, state->anim_E8);
        break;
    default:
        if (state->flags_EC & 1) {
            battle_cut_draw_character(object, state->anim_E6);
        } else {
            battle_cut_draw_character(object, state->anim_E4);
        }
        break;
    case 3:
    case 13:
    case 15:
        battle_cut_draw_character(object, state->anim_E6);
        break;
    }

    if ((battle_debug_flags & 0x10000000) && eligible) {
        battle_resources_ready();
    }
}
