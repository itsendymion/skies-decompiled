typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct WanderingActorMachineAnimList {
    s32 count;
    void *entries[1];
} WanderingActorMachineAnimList;

typedef struct WanderingActorMachineState {
    u8 pad_00[0x28];
    s32 mode_28;
    u8 pad_2C[0x0C];
    u32 busy_38;
} WanderingActorMachineState;

typedef struct WanderingActorMachineController {
    u8 pad_00[0x10];
    WanderingActorMachineState *state_10;
    u8 pad_14[0x08];
    WanderingActorMachineAnimList *anims_1C;
    u8 pad_20[0x24];
    Vec3f point_44;
} WanderingActorMachineController;

typedef struct WanderingActorMachineObject {
    u8 pad_000[0x38];
    Vec3f position_38;
    s32 rotation_44[3];
    u8 pad_050[0x0C];
    Vec3f velocity_5C;
    u8 pad_068[0x04];
    s32 turn_6C;
    u8 pad_070[0x78];
    u32 anim_value_E8;
    u8 pad_0EC[0x04];
    u32 previous_value_F0;
    u8 pad_0F4[0x10];
    Vec3f waypoint_104;
    s32 target_rotation_110[3];
    u8 pad_11C[0x48];
    f32 speed_164;
    s16 state_168;
    u8 pad_16A[0x06];
    u16 anim_170;
    u16 next_anim_172;
    u8 pad_174[0x0C];
    s32 timer_180;
    u8 pad_184[0x08];
    f32 blend_18C;
    f32 value_190;
    u8 pad_194[0x04];
    s32 active_198;
    s32 value_19C;
    f32 saved_blend_1A0;
    f32 blend_rate_1A4;
    u8 pad_1A8[0x10];
    void *collision_1B8;
    u8 pad_1BC[0x0C];
    WanderingActorMachineController *controller_1C8;
    u8 pad_1CC[0x32];
    s16 timer_1FE;
    s16 timer_200;
    u8 pad_202[0x16];
    u32 target_218;
    u8 idle_anim_21C;
    u8 return_state_21D;
    u8 pad_21E[0x36];
    f32 value_254;
} WanderingActorMachineObject;

extern f32 route_actor_move_probe_step[3];
extern Vec3f route_actor_probe_offset;
extern f32 lbl_80349A2C;
extern f32 lbl_80349A50;
extern f32 lbl_80349A38;
extern f32 lbl_80349A40;
extern f32 lbl_80349A58;

extern s32 controller_table_nonempty(WanderingActorMachineObject *object);
extern s32 route_parameter_count_at_least(WanderingActorMachineObject *object, s32 value);
extern void follower_place_beside_ship(WanderingActorMachineObject *object);
extern void route_object_draw_by_state(WanderingActorMachineObject *object);
extern void route_object_draw_with_textures(WanderingActorMachineObject *object);
extern void route_object_draw_plain_wrapped(WanderingActorMachineObject *object);
extern void actor_record_motion_restart(WanderingActorMachineObject *object, u32 index);
extern void menu_rotate_length_vector(u32 *arg0, Vec3f *velocity, f32 speed);
extern void actor_publish_collision_transform(WanderingActorMachineObject *object);
extern s32 route_actor_probe_move(WanderingActorMachineObject *object, s32 *rotation, void *direction);
extern void route_actor_corner_point(WanderingActorMachineObject *object, u8 index, Vec3f *output);
extern void actor_record_rotation_angles(WanderingActorMachineObject *object, s32 *rotation);
extern s32 point_is_behind_direction_xz(Vec3f *position, Vec3f *target, Vec3f *velocity);
extern s32 points_within_xz_distance(Vec3f *position, Vec3f *target, f32 range);
extern u32 actor_record_motion_entry(WanderingActorMachineObject *object, u32 index);
extern void route_object_clear_draw_state(WanderingActorMachineObject *object);
extern void record_rotation_between_points(Vec3f *position, Vec3f *target, s32 *rotation);
extern int ground_floor_position(Vec3f *position, void *collision);
extern void route_actor_begin_height_move(WanderingActorMachineObject *object, s32 target, s32 speed, f32 *previous);
extern int game_rand(void);
extern int fn_8025A1A4(float value);

static inline s32 is_ready(WanderingActorMachineObject *object)
{
    s32 ready = 0;

    if (object != 0 && controller_table_nonempty(object) != 0 && route_parameter_count_at_least(object, 14) != 0) {
        ready = 1;
    }
    return ready;
}

static inline void play_idle(WanderingActorMachineObject *object)
{
    if (object != 0) {
        follower_place_beside_ship(object);
        route_object_draw_by_state(object);
    }
}

static inline void play_move(WanderingActorMachineObject *object)
{
    if (object != 0) {
        follower_place_beside_ship(object);
        route_object_draw_with_textures(object);
    }
}

static inline void animate(WanderingActorMachineObject *object)
{
    if (object != 0) {
        if (route_parameter_count_at_least(object, 14) != 0 && object->controller_1C8->state_10->busy_38 == 0) {
            play_move(object);
        } else {
            play_idle(object);
        }
    }
}

static inline void set_anim(WanderingActorMachineObject *object, int anim)
{
    if (object != 0 && anim != object->anim_170 && object != 0) {
        object->anim_170 = anim;
        actor_record_motion_restart(object, object->anim_170);
    }
}

static inline void set_idle_anim(WanderingActorMachineObject *object, u8 anim)
{
    if (object != 0 && anim != object->anim_170 && object != 0) {
        object->anim_170 = anim;
        actor_record_motion_restart(object, object->anim_170);
    }
}


static inline u8 idle_anim(WanderingActorMachineObject *object)
{
    u8 anim = 1;

    if (object != 0) {
        anim = object->idle_anim_21C;
    }
    return anim;
}


static inline void collide(Vec3f *position, void *collision)
{
    if (position != 0 && collision != 0) {
        ground_floor_position(position, collision);
    }
}

static inline void advance_rotation(WanderingActorMachineObject *object, s32 *done)
{
    if (object != 0) {
        s16 remaining;

        *done = 0;
        object->rotation_44[1] += object->turn_6C;
        remaining = object->target_rotation_110[1] - object->rotation_44[1];
        if ((object->turn_6C > 0 && remaining <= 0) || (object->turn_6C <= 0 && remaining >= 0)) {
            *done = 1;
            object->rotation_44[0] = object->target_rotation_110[0];
            object->rotation_44[1] = object->target_rotation_110[1];
            object->rotation_44[2] = object->target_rotation_110[2];
        }
    }
    actor_publish_collision_transform(object);
}

static inline void slow_turn(WanderingActorMachineObject *object)
{
    if (object != 0 && object->turn_6C != 0) {
        s32 turn = object->turn_6C;
        s32 slowed = (s32)((f32)turn - lbl_80349A2C * (f32)turn);

        if (slowed == 0) {
            slowed = turn;
        }
        object->turn_6C = slowed;
    }
}

#define TICK(field) \
    do { \
        s16 value = (field); \
        if (value > 0) { \
            value--; \
        } \
        (field) = value; \
    } while (0)

static inline void start_anim(WanderingActorMachineObject *object, u16 anim)
{
    if (object != 0) {
        object->anim_170 = anim;
        actor_record_motion_restart(object, object->anim_170);
    }
}

static inline void stop_with_anim(WanderingActorMachineObject *object, u8 anim)
{
    if (object != 0) {
        f32 zero = 0.0f;

        object->velocity_5C.x = zero;
        object->velocity_5C.y = zero;
        object->velocity_5C.z = zero;
        set_anim(object, anim);
    }
}

static inline void follow_rotation(WanderingActorMachineObject *object)
{
    if (object != 0 && object->rotation_44 != 0) {
        menu_rotate_length_vector((u32 *)object->rotation_44, &object->velocity_5C, object->speed_164);
        object->velocity_5C.y = 0.0f;
    }
}

static inline s32 move_toward(WanderingActorMachineObject *object, f32 speed, s32 *rotation)
{
    s32 moved = 0;

    if (object != 0) {
        route_actor_move_probe_step[2] = speed;
        if (route_actor_probe_move(object, rotation, route_actor_move_probe_step) != 0) {
            moved = 1;
        }
    }
    return moved;
}

static inline void try_turn(WanderingActorMachineObject *object, s32 direction, u8 steps, s32 *turned)
{
    *turned = 0;
    if (object != 0 && object->controller_1C8 != 0) {
        s32 rotation[3];
        s32 quarter;

        actor_record_rotation_angles(object, rotation);
        quarter = (s32)(lbl_80349A40 * (360.0f * (f32)direction * lbl_80349A58));
        rotation[1] += quarter * steps;
        if (move_toward(object, object->speed_164, rotation)) {
            *turned = 1;
        }
    }
}

static inline void turn_step(WanderingActorMachineObject *object, u8 steps, s32 *turned)
{
    if (object != 0 && route_parameter_count_at_least(object, 14) != 0) {
        s32 direction;

        switch (object->controller_1C8->state_10->mode_28) {
        case 5:
        case 6:
            direction = -1;
            break;
        case 7:
        case 8:
            direction = 1;
            break;
        default:
            direction = 1;
            break;
        }
        try_turn(object, direction, steps, turned);
    }
}

static inline void reset_anim(WanderingActorMachineObject *object, u8 anim)
{
    if (object != 0) {
        if (anim != object->anim_170) {
            f32 zero;

            object->anim_170 = anim;
            zero = 0.0f;
            object->blend_18C = zero;
            object->blend_rate_1A4 = zero;
            object->active_198 = 0;
            object->value_19C = 0;
            object->anim_value_E8 = actor_record_motion_entry(object, anim);
        }
        if (object != 0) {
            if (object->previous_value_F0 == object->anim_value_E8) {
                object->blend_18C = object->saved_blend_1A0;
            } else if (route_parameter_count_at_least(object, 14) == 0 || object->controller_1C8->state_10->busy_38 != 0) {
                route_object_clear_draw_state(object);
            }
        }
    }
}

static inline void face_waypoint(WanderingActorMachineObject *object, u8 waypoint)
{
    if (object != 0) {
        s32 rotation[3];

        route_actor_corner_point(object, waypoint, &object->waypoint_104);
        record_rotation_between_points(&object->position_38, &object->waypoint_104, rotation);
        route_actor_begin_height_move(object, rotation[1], 0x888, &object->value_254);
    }
}

static inline u8 next_waypoint(WanderingActorMachineObject *object, char waypoint)
{
    u8 next = 4;

    if (object != 0) {
        Vec3f target;
        u8 candidate = waypoint + 1;

        candidate %= 4;
        route_actor_corner_point(object, candidate, &target);
        if (points_within_xz_distance(&object->position_38, &target, object->speed_164 * lbl_80349A38) == 0) {
            next = candidate;
        } else {
            next = waypoint;
        }
    }
    return next;
}

static inline void turn_update(WanderingActorMachineObject *object, s32 *done, f32 previous)
{
    if (object != 0) {
        advance_rotation(object, done);
        slow_turn(object);
        animate(object);
        if (*done) {
            object->value_190 = previous;
        }
    }
}

void wandering_actor_machine(WanderingActorMachineObject *arg)
{
    WanderingActorMachineObject *object = arg;
    f32 previous;
    s32 moved;
    WanderingActorMachineController *controller;

    if (object == 0) {
        return;
    }

    switch (object->state_168) {
    case 0:
        if (!is_ready(object)) {
            object->state_168 = 10;
            break;
        }
        start_anim(object, object->next_anim_172 & 0xFF);
        object->return_state_21D = 0;
        route_actor_corner_point(object, object->return_state_21D, &object->waypoint_104);
        object->timer_1FE = 90;
        object->state_168 = 1;
    case 1: {
        s32 turned = 0;

        turn_step(object, object->return_state_21D, &turned);
        if (!turned) {
            animate(object);
            object->state_168 = 3;
            break;
        }
        follow_rotation(object);
        set_anim(object, object->next_anim_172 & 0xFF);
        object->state_168 = 2;
    }
    case 2: {
        u8 anim;

        TICK(object->timer_1FE);
        if (object->timer_1FE <= 0) {
            anim = 0;
            if (lbl_80349A50 * (f32)game_rand() < lbl_80349A38) {
                anim = 0;
                if (controller_table_nonempty(object) != 0) {
                    u8 picks[8];
                    u32 count = 0;

                    if (controller_table_nonempty(object) != 0) {
                        s32 limit = object->controller_1C8->anims_1C->count - 40;
                        s32 available = limit > 5 ? 5 : limit;
                        if (available > 0) {
                            u8 *list;
                            s32 last;
                            u8 index;

                            last = available + 39;
                            list = picks;
                            for (index = 40, count = 0; index <= last; index++) {
                                controller = object->controller_1C8;
                                if (controller->anims_1C->entries[index] != 0) {
                                    list[count++] = index;
                                }
                            }
                        }
                    }
                    if (count != 0) {
                        anim = picks[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
                    }
                }
            }
            if (anim != 0) {
                stop_with_anim(object, anim);
                object->state_168 = 6;
                goto walked;
            }
        }
        moved = 0;
        if (object != 0) {
            f32 y;
            f32 z;
            f32 x;
            x = object->position_38.x;
            y = object->position_38.y;
            z = object->position_38.z;

            object->position_38.x = x + object->velocity_5C.x;
            object->position_38.y += object->velocity_5C.y;
            object->position_38.z += object->velocity_5C.z;
            actor_publish_collision_transform(object);
            moved = route_actor_probe_move(object, object->rotation_44, &route_actor_probe_offset);
            if (moved == 0) {
                object->position_38.x = x;
                object->position_38.y = y;
                object->position_38.z = z;
                actor_publish_collision_transform(object);
            }
        }
        if (moved == 0) {
            object->state_168 = 3;
        } else if (point_is_behind_direction_xz(&object->position_38, &object->waypoint_104, &object->velocity_5C) != 0) {
            u8 next = next_waypoint(object, object->return_state_21D);

            if (next == 4) {
                object->state_168 = 10;
            } else {
                object->return_state_21D = next;
                object->state_168 = 8;
            }
        }
    walked:
        collide(&object->position_38, object->collision_1B8);
        if (object->timer_1FE <= 0) {
            object->timer_1FE = 90;
        }
        animate(object);
        break;
    }
    case 3:
        set_idle_anim(object, idle_anim(object));
        {
            f32 zero = 0.0f;

            object->velocity_5C.x = zero;
            object->velocity_5C.y = zero;
            object->velocity_5C.z = zero;
        }
        object->timer_180 = 90;
        object->state_168 = 4;
    case 4: {
        s32 timer;

        animate(object);
        TICK(object->timer_1FE);
        timer = object->timer_180;
        if (timer > 0) {
            timer--;
        }
        object->timer_180 = timer;
        if (timer <= 0) {
            object->active_198 = 0;
            object->state_168 = 5;
        }
        break;
    }
    case 5:
        animate(object);
        TICK(object->timer_1FE);
        if (object->active_198 != 0) {
            if (object->timer_1FE <= 0) {
                u8 anim;

                anim = 0;
                if (lbl_80349A50 * (f32)game_rand() < lbl_80349A38) {
                    anim = 0;
                    if (controller_table_nonempty(object) != 0) {
                        u8 picks[8];
                        u32 count = 0;

                        if (controller_table_nonempty(object) != 0) {
                            s32 limit = object->controller_1C8->anims_1C->count - 40;
                            s32 available = limit > 5 ? 5 : limit;
                            if (available > 0) {
                                u8 *list;
                                s32 last;
                                u8 index;

                                last = available + 39;
                                list = picks;
                                for (index = 40, count = 0; index <= last; index++) {
                                    controller = object->controller_1C8;
                                    if (controller->anims_1C->entries[index] != 0) {
                                        list[count++] = index;
                                    }
                                }
                            }
                        }
                        if (count != 0) {
                            anim = picks[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
                        }
                    }
                }
                if (anim != 0) {
                    stop_with_anim(object, anim);
                    object->state_168 = 6;
                    break;
                }
            }
            object->timer_1FE = 90;
            object->state_168 = 1;
        }
        break;
    case 6:
        animate(object);
        TICK(object->timer_1FE);
        if (object->active_198 != 0) {
            if (object->timer_1FE <= 0) {
                u8 anim;

                anim = 0;
                if (lbl_80349A50 * (f32)game_rand() < lbl_80349A38) {
                    anim = 0;
                    if (controller_table_nonempty(object) != 0) {
                        u8 picks[8];
                        u32 count = 0;

                        if (controller_table_nonempty(object) != 0) {
                            s32 limit = object->controller_1C8->anims_1C->count - 40;
                            s32 available = limit > 5 ? 5 : limit;
                            if (available > 0) {
                                u8 *list;
                                s32 last;
                                u8 index;

                                last = available + 39;
                                list = picks;
                                for (index = 40, count = 0; index <= last; index++) {
                                    controller = object->controller_1C8;
                                    if (controller->anims_1C->entries[index] != 0) {
                                        list[count++] = index;
                                    }
                                }
                            }
                        }
                        if (count != 0) {
                            anim = picks[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
                        }
                    }
                }
                if (anim != 0) {
                    stop_with_anim(object, anim);
                    break;
                }
            }
            object->timer_1FE = 90;
            object->state_168 = 1;
        }
        break;
    case 7:
        if (!is_ready(object)) {
            object->state_168 = 10;
            break;
        }
        reset_anim(object, idle_anim(object));
        object->timer_1FE = 90;
        object->state_168 = 8;
    case 8:
        face_waypoint(object, object->return_state_21D);
        object->state_168 = 9;
    case 9: {
        s32 done = 1;

        previous = object->value_254;
        if (object != 0) {
            turn_update(object, &done, previous);
        }
        if (done) {
            if (points_within_xz_distance(&object->position_38, &object->controller_1C8->point_44,
                            object->speed_164 * lbl_80349A38) == 0) {
                object->state_168 = 1;
            } else {
                u8 anim;

                object->position_38.x = object->controller_1C8->point_44.x;
                object->position_38.y = object->controller_1C8->point_44.y;
                object->position_38.z = object->controller_1C8->point_44.z;
                anim = 0;
                if (lbl_80349A50 * (f32)game_rand() < lbl_80349A38) {
                    anim = 0;
                    if (controller_table_nonempty(object) != 0) {
                        u8 picks[8];
                        u32 count = 0;

                        if (controller_table_nonempty(object) != 0) {
                            s32 limit = object->controller_1C8->anims_1C->count - 45;
                            s32 available = limit > 5 ? 5 : limit;
                            if (available > 0) {
                                u8 *list;
                                s32 last;
                                u8 index;

                                last = available + 44;
                                list = picks;
                                for (index = 45, count = 0; index <= last; index++) {
                                    controller = object->controller_1C8;
                                    if (controller->anims_1C->entries[index] != 0) {
                                        list[count++] = index;
                                    }
                                }
                            }
                        }
                        if (count != 0) {
                            anim = picks[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
                        }
                    }
                }
                if (anim == 0) {
                    object->state_168 = 1;
                } else {
                    set_anim(object, anim);
                    object->state_168 = 6;
                }
            }
        }
        break;
    }
    case 10:
    default:
        if (object != 0) {
            controller_table_nonempty(object);
            route_parameter_count_at_least(object, 14);
            if (object != 0) {
                follower_place_beside_ship(object);
                route_object_draw_plain_wrapped(object);
            }
        }
        break;
    }
}
