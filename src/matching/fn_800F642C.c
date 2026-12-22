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

typedef struct RoamingActorMachineAnimList {
    s32 count;
    void *entries[1];
} RoamingActorMachineAnimList;

typedef struct RoamingActorMachineState {
    u8 pad_00[0x38];
    u32 busy_38;
} RoamingActorMachineState;

typedef struct RoamingActorMachineController {
    u8 pad_00[0x10];
    RoamingActorMachineState *state_10;
    u8 pad_14[0x08];
    RoamingActorMachineAnimList *anims_1C;
} RoamingActorMachineController;

typedef struct RoamingActorMachineObject {
    u8 pad_000[0x38];
    Vec3f position_38;
    s32 rotation_44[3];
    u8 pad_050[0x0C];
    Vec3f velocity_5C;
    u8 pad_068[0x04];
    s32 turn_6C;
    u8 pad_070[0x94];
    Vec3f saved_104;
    s32 target_rotation_110[3];
    u8 pad_11C[0x48];
    f32 speed_164;
    s16 state_168;
    u8 pad_16A[0x06];
    u16 anim_170;
    u16 next_anim_172;
    u8 pad_174[0x0C];
    s32 timer_180;
    u8 pad_184[0x0C];
    f32 value_190;
    u8 pad_194[0x04];
    s32 active_198;
    u8 pad_19C[0x1C];
    void *collision_1B8;
    u8 pad_1BC[0x0C];
    RoamingActorMachineController *controller_1C8;
    u8 pad_1CC[0x32];
    s16 timer_1FE;
    s16 timer_200;
    u8 pad_202[0x16];
    u32 target_218;
    u8 idle_anim_21C;
    u8 return_state_21D;
    u8 pad_21E[0x36];
    f32 value_254;
} RoamingActorMachineObject;

extern u32 roaming_actor_walk_angles[3];
extern Vec3f route_actor_probe_offset;
extern f32 lbl_80349A28;
extern f32 lbl_80349A2C;
extern f32 lbl_80349A50;

extern s32 controller_table_nonempty(RoamingActorMachineObject *object);
extern s32 route_parameter_count_at_least(RoamingActorMachineObject *object, s32 value);
extern void follower_place_beside_ship(RoamingActorMachineObject *object);
extern void route_object_draw_by_state(RoamingActorMachineObject *object);
extern void route_object_draw_with_textures(RoamingActorMachineObject *object);
extern void route_object_draw_plain_wrapped(RoamingActorMachineObject *object);
extern void actor_record_motion_restart(RoamingActorMachineObject *object, u32 index);
extern void menu_rotate_length_vector(u32 *arg0, Vec3f *velocity, f32 speed);
extern void actor_publish_collision_transform(RoamingActorMachineObject *object);
extern s32 route_actor_probe_move(RoamingActorMachineObject *object, s32 *rotation, Vec3f *direction);
extern s16 route_actor_choose_move_retreat(RoamingActorMachineObject *object, s32 blocked);
extern s16 route_actor_choose_move(RoamingActorMachineObject *object, s32 blocked);
extern s16 roaming_actor_choose_move(RoamingActorMachineObject *object, s32 blocked);
extern int ground_floor_position(Vec3f *position, void *collision);
extern void route_actor_begin_height_move(RoamingActorMachineObject *object, s32 target, s32 speed, f32 *previous);
extern int game_rand(void);
extern int fn_8025A1A4(float value);

static inline s32 is_ready(RoamingActorMachineObject *object)
{
    s32 ready = 0;

    if (object != 0 && controller_table_nonempty(object) != 0 && route_parameter_count_at_least(object, 14) != 0) {
        ready = 1;
    }
    return ready;
}

static inline void play_idle(RoamingActorMachineObject *object)
{
    if (object != 0) {
        follower_place_beside_ship(object);
        route_object_draw_by_state(object);
    }
}

static inline void play_move(RoamingActorMachineObject *object)
{
    if (object != 0) {
        follower_place_beside_ship(object);
        route_object_draw_with_textures(object);
    }
}

static inline void animate(RoamingActorMachineObject *object)
{
    if (object != 0) {
        if (route_parameter_count_at_least(object, 14) != 0 && object->controller_1C8->state_10->busy_38 == 0) {
            play_move(object);
        } else {
            play_idle(object);
        }
    }
}

static inline void set_anim(RoamingActorMachineObject *object, u8 anim)
{
    if (object != 0 && anim != object->anim_170 && object != 0) {
        object->anim_170 = anim;
        actor_record_motion_restart(object, object->anim_170);
    }
}

static inline void set_velocity(RoamingActorMachineObject *object, u32 *direction)
{
    if (object != 0 && direction != 0) {
        menu_rotate_length_vector(direction, &object->velocity_5C, object->speed_164);
        object->velocity_5C.y = lbl_80349A28;
    }
}

static inline void aim(RoamingActorMachineObject *object, u32 target)
{
    if (object != 0) {
        roaming_actor_walk_angles[1] = target;
        set_velocity(object, roaming_actor_walk_angles);
    }
}

static inline u8 idle_anim(RoamingActorMachineObject *object)
{
    u8 anim = 1;

    if (object != 0) {
        anim = object->idle_anim_21C;
    }
    return anim;
}

static inline void halt(RoamingActorMachineObject *object)
{
    if (object != 0) {
        set_anim(object, idle_anim(object));
        if (object != 0) {
            f32 zero = lbl_80349A28;

            object->velocity_5C.x = zero;
            object->velocity_5C.y = zero;
            object->velocity_5C.z = zero;
            object->timer_180 = 90;
        }
    }
}

static inline void turn_to(RoamingActorMachineObject *object, u32 target)
{
    if (object != 0) {
        route_actor_begin_height_move(object, target, 0x888, &object->value_254);
        set_anim(object, object->next_anim_172 & 0xFF);
    }
}

static inline void save_position(RoamingActorMachineObject *object)
{
    object->saved_104.x = object->position_38.x;
    object->saved_104.y = object->position_38.y;
    object->saved_104.z = object->position_38.z;
}

static inline void collide(Vec3f *position, void *collision)
{
    if (position != 0 && collision != 0) {
        ground_floor_position(position, collision);
    }
}

static inline void count_down(RoamingActorMachineObject *object)
{
    if (object != 0) {
        s32 timer;

        animate(object);
        timer = object->timer_180;
        if (timer > 0) {
            timer--;
        }
        object->timer_180 = timer;
        if (timer <= 0) {
            object->active_198 = 0;
        }
    }
}

static inline void advance_rotation(RoamingActorMachineObject *object, s32 *done)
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

static inline void slow_turn(RoamingActorMachineObject *object)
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

void roaming_actor_machine(RoamingActorMachineObject *arg)
{
    RoamingActorMachineObject *object = arg;
    f32 previous;
    s32 moved;

    if (object == 0) {
        return;
    }

    switch (object->state_168) {
    case 0:
    case 1:
        object->return_state_21D = 21;
        if (!is_ready(object)) {
            object->state_168 = 21;
            break;
        }
        save_position(object);
        object->timer_1FE = 90;
        object->timer_200 = 300;
        object->target_218 = object->rotation_44[1];
        object->state_168 = 2;
    case 2:
        aim(object, object->target_218);
        set_anim(object, object->next_anim_172 & 0xFF);
        object->state_168 = 3;
    case 3:
        TICK(object->timer_1FE);
        TICK(object->timer_200);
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

        object->state_168 = route_actor_choose_move_retreat(object, moved == 0);
        if (moved != 0 && object->state_168 != 3 && object->state_168 != 6) {
            save_position(object);
        }
        collide(&object->position_38, object->collision_1B8);
        if (object->timer_1FE <= 0) {
            object->timer_1FE = 90;
        }
        if (object->timer_200 <= 0) {
            object->timer_200 = 300;
        }
        animate(object);
        break;
    case 4:
        halt(object);
        object->state_168 = 5;
    case 5:
        TICK(object->timer_200);
        TICK(object->timer_1FE);
        count_down(object);
        object->state_168 = 6;
        break;
    case 6:
        TICK(object->timer_200);
        TICK(object->timer_1FE);
        animate(object);
        if (object->active_198 != 0) {
            object->state_168 = route_actor_choose_move_retreat(object, 1);
            if (object->state_168 != 4) {
                object->timer_1FE = 90;
            }
            if (object->timer_200 <= 0) {
                object->timer_200 = 300;
            }
        }
        break;
    case 7:
        turn_to(object, object->target_218);
        object->state_168 = 8;
    case 8: {
        s32 done = 1;

        previous = object->value_254;

        if (object != 0) {
            advance_rotation(object, &done);
            slow_turn(object);
            animate(object);
            if (done) {
                object->value_190 = previous;
            }
        }
        if (done) {
            object->state_168 = object->return_state_21D;
        }
        break;
    }
    case 9:
        aim(object, object->target_218);
        set_anim(object, object->next_anim_172 & 0xFF);
        object->state_168 = 10;
    case 10:
        TICK(object->timer_1FE);
        moved = 0;
        if (object != 0) {
            f32 x;
            f32 y;
            f32 z;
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

        object->state_168 = route_actor_choose_move(object, moved == 0);
        if (moved != 0 && object->state_168 != 10 && object->state_168 != 13) {
            save_position(object);
        }
        collide(&object->position_38, object->collision_1B8);
        if (object->timer_1FE <= 0) {
            object->timer_1FE = 90;
        }
        animate(object);
        break;
    case 11:
        halt(object);
        object->state_168 = 12;
    case 12:
        TICK(object->timer_1FE);
        count_down(object);
        object->state_168 = 13;
        break;
    case 13:
        TICK(object->timer_1FE);
        animate(object);
        if (object->active_198 != 0) {
            object->state_168 = route_actor_choose_move(object, 1);
            if (object->state_168 != 11) {
                object->timer_1FE = 90;
            }
        }
        break;
    case 14:
        aim(object, object->target_218);
        set_anim(object, object->next_anim_172 & 0xFF);
        object->state_168 = 15;
    case 15:
        TICK(object->timer_1FE);
        moved = 0;
        if (object != 0) {
            f32 x;
            f32 y;
            f32 z;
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

        object->state_168 = roaming_actor_choose_move(object, moved == 0);
        if (moved != 0 && object->state_168 != 15 && object->state_168 != 18) {
            save_position(object);
        }
        collide(&object->position_38, object->collision_1B8);
        if (object->timer_1FE <= 0) {
            object->timer_1FE = 90;
        }
        animate(object);
        break;
    case 16:
        halt(object);
        object->state_168 = 17;
    case 17:
        TICK(object->timer_1FE);
        count_down(object);
        object->state_168 = 18;
        break;
    case 18:
        TICK(object->timer_1FE);
        animate(object);
        if (object->active_198 != 0) {
            object->state_168 = roaming_actor_choose_move(object, 1);
            if (object->state_168 != 16) {
                object->timer_1FE = 90;
            }
        }
        break;
    case 19: {
        u16 anim = 0;

        if (controller_table_nonempty(object) != 0) {
            u8 picks[8];
            u32 count = 0;

            if (controller_table_nonempty(object) != 0) {
                s32 limit = object->controller_1C8->anims_1C->count - 45;
                s32 available = limit > 5 ? 5 : limit;
                if (available > 0) {
                    u8 *list;
                    RoamingActorMachineController *controller;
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
        set_anim(object, anim);
        object->state_168 = 20;
    }
    case 20:
        animate(object);
        if (object->active_198 != 0) {
            object->state_168 = route_actor_choose_move_retreat(object, 1);
        }
        break;
    case 21:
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
