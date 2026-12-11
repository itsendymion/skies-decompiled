typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldPuzzleLeadMotionMachineVec3f {
    f32 x;
    f32 y;
    f32 z;
} FieldPuzzleLeadMotionMachineVec3f;

typedef struct FieldPuzzleLeadMotionMachineVec3u {
    u32 x;
    u32 y;
    u32 z;
} FieldPuzzleLeadMotionMachineVec3u;

typedef struct FieldPuzzleLeadMotionMachineRoute {
    u8 pad_000[0x38];
    FieldPuzzleLeadMotionMachineVec3f position;
    FieldPuzzleLeadMotionMachineVec3u rotation;
    u8 pad_050[0x0C];
    FieldPuzzleLeadMotionMachineVec3f velocity;
    FieldPuzzleLeadMotionMachineVec3u angular_velocity;
    u8 pad_074[0x90];
    FieldPuzzleLeadMotionMachineVec3f saved_position;
    FieldPuzzleLeadMotionMachineVec3u saved_rotation;
    u8 pad_11C[0x48];
    f32 motion_scale;
    s16 state;
    u8 pad_16A[6];
    u16 animation;
    u16 requested_animation;
    u8 pad_174[0x0C];
    s32 short_counter;
    u8 pad_184[8];
    f32 field_18C;
    f32 completion;
    u8 pad_194[4];
    s32 active;
    u8 pad_19C[0x52];
    s8 saved_animation;
    u8 pad_1EF[0x0D];
    s16 short_timer;
    s16 long_timer;
    s16 saved_state;
    s16 field_202;
    s16 interrupt_flag;
    u8 pad_206[6];
    u32 target_rotation;
    u8 pad_210[0x0C];
    u8 requested_animation_byte;
    u8 resume_state;
    u8 pad_21E[0x12];
    u16 bob_angle;
    u16 history_index;
} FieldPuzzleLeadMotionMachineRoute;

extern s32 field_puzzle_mode;
extern s32 field_puzzle_alert_state;
extern FieldPuzzleLeadMotionMachineVec3u lead_motion_rotation;
extern FieldPuzzleLeadMotionMachineVec3u field_puzzle_descriptors[30];
extern FieldPuzzleLeadMotionMachineVec3f field_puzzle_slots[30];

extern s32 controller_table_nonempty(FieldPuzzleLeadMotionMachineRoute *route);
extern s32 route_parameter_count_at_least(FieldPuzzleLeadMotionMachineRoute *route, s32 threshold);
extern void actor_record_motion_restart(FieldPuzzleLeadMotionMachineRoute *route, u16 animation);
extern void menu_rotate_length_vector(FieldPuzzleLeadMotionMachineVec3u *target,
                        FieldPuzzleLeadMotionMachineVec3f *velocity, f32 scale);
extern void actor_publish_collision_transform(FieldPuzzleLeadMotionMachineRoute *route);
extern void route_object_draw_with_textures(FieldPuzzleLeadMotionMachineRoute *route);
extern s32 field_puzzle_lead_plan_wander(FieldPuzzleLeadMotionMachineRoute *route, s32 finishing);
extern s32 field_puzzle_lead_plan_chase(FieldPuzzleLeadMotionMachineRoute *route, s32 finishing);
extern s32 field_puzzle_lead_plan_approach(FieldPuzzleLeadMotionMachineRoute *route, s32 finishing);
extern s32 field_puzzle_lead_plan_wander_fixed(FieldPuzzleLeadMotionMachineRoute *route, s32 finishing);
extern f32 fn_80262840(f32 angle);

static inline void set_animation(FieldPuzzleLeadMotionMachineRoute *route, u16 animation)
{
    if (route != 0 && animation != route->animation) {
        if (route != 0) {
            route->animation = animation;
            actor_record_motion_restart(route, route->animation);
        }
    }
}

static inline void sync_animation(FieldPuzzleLeadMotionMachineRoute *route)
{
    u16 animation;

    animation = route->requested_animation;
    if (route != 0) {
        if (animation != route->animation && route != 0) {
            route->animation = animation;
            actor_record_motion_restart(route, route->animation);
        }
    }
}

static inline void service_route_inner(FieldPuzzleLeadMotionMachineRoute *route)
{
    if (route != 0) {
        route_object_draw_with_textures(route);
    }
}

static inline void service_route(FieldPuzzleLeadMotionMachineRoute *route)
{
    if (route != 0) {
        service_route_inner(route);
    }
}

static inline void decrement_timers(FieldPuzzleLeadMotionMachineRoute *route)
{
    s16 value;

    value = route->short_timer;
    if (value > 0) {
        value--;
    }
    route->short_timer = value;

    value = route->long_timer;
    if (value > 0) {
        value--;
    }
    route->long_timer = value;
}

static inline void decrement_short_timer(FieldPuzzleLeadMotionMachineRoute *route)
{
    s16 value;

    value = route->short_timer;
    if (value > 0) {
        value--;
    }
    route->short_timer = value;
}

static inline s32 integrate_position(FieldPuzzleLeadMotionMachineRoute *route)
{
    s32 result;

    result = 0;
    if (route != 0) {
        route->position.x += route->velocity.x;
        route->position.y += route->velocity.y;
        route->position.z += route->velocity.z;
        actor_publish_collision_transform(route);
        result = 1;
    }
    return result;
}

static inline void setup_target_velocity(FieldPuzzleLeadMotionMachineRoute *route)
{
    FieldPuzzleLeadMotionMachineVec3u *target;
    u32 target_rotation;

    target_rotation = route->target_rotation;
    if (route != 0) {
        target = &lead_motion_rotation;
        target->y = target_rotation;
        if (route != 0 && target != 0) {
            menu_rotate_length_vector(target, &route->velocity, route->motion_scale);
            route->velocity.y = 0.0f;
        }
    }
    sync_animation(route);
}

static inline void begin_turn(FieldPuzzleLeadMotionMachineRoute *route, u32 target_rotation)
{
    s32 turn;

    if (route != 0) {
        turn = 0;
        route->angular_velocity.x = turn;
        route->angular_velocity.y = turn;
        route->angular_velocity.z = turn;
        route->velocity.x = 0.0f;
        route->velocity.y = 0.0f;
        route->velocity.z = 0.0f;
        route->rotation.y = (s16)route->rotation.y;
        route->saved_rotation.x = route->rotation.x;
        route->saved_rotation.y = route->rotation.y;
        route->saved_rotation.z = route->rotation.z;
        route->saved_rotation.y = (s16)target_rotation;
        if (route != 0) {
            s32 difference = (s16)(route->saved_rotation.y - route->rotation.y);

            if (difference < 0) {
                turn = -0x888;
            } else if ((s16)difference > 0) {
                turn = 0x888;
            }
        }
        route->angular_velocity.y = turn;
    }
}

static inline void turn_toward(FieldPuzzleLeadMotionMachineRoute *route, u32 target_rotation)
{
    if (route != 0) {
        begin_turn(route, target_rotation);
        sync_animation(route);
    }
}

static inline void damp_turn(FieldPuzzleLeadMotionMachineRoute *route)
{
    s32 speed;
    s32 reduced;

    if (route != 0) {
        speed = route->angular_velocity.y;
        if (speed != 0) {
            reduced = (s32)(-(0.016666668f * (f32)speed - (f32)speed));
            if (reduced == 0) {
                reduced = speed;
            }
            route->angular_velocity.y = reduced;
        }
    }
}

static inline void stop_for_counter(FieldPuzzleLeadMotionMachineRoute *route, s16 next_state)
{
    f32 zero;

    if (route != 0) {
        sync_animation(route);
        if (route != 0) {
            zero = 0.0f;
            route->velocity.x = zero;
            route->velocity.y = zero;
            route->velocity.z = zero;
            route->short_counter = 15;
        }
    }
    route->state = next_state;
}

static inline void service_counter_short(FieldPuzzleLeadMotionMachineRoute *route)
{
    s32 counter;

    decrement_short_timer(route);
    if (route != 0) {
        service_route(route);
        counter = route->short_counter;
        if (counter > 0) {
            counter--;
        }
        counter = (s16)counter;
        route->short_counter = counter;
        if (counter <= 0) {
            route->active = 0;
        }
    }
}

static inline void service_wait_both(FieldPuzzleLeadMotionMachineRoute *route,
                              s32 (*update)(FieldPuzzleLeadMotionMachineRoute *, s32),
                              s16 stop_state)
{
    s32 timer;

    timer = route->long_timer;
    if ((s16)timer > 0) {
        timer--;
    }
    route->long_timer = timer;
    decrement_short_timer(route);
    route_object_draw_with_textures(route);
    if (route->active != 0) {
        route->state = update(route, 1);
        if (route->state != stop_state) {
            route->short_timer = 90;
        }
        if (route->long_timer <= 0) {
            route->long_timer = 300;
        }
    }
}

static inline void service_wait_short(FieldPuzzleLeadMotionMachineRoute *route,
                               s32 (*update)(FieldPuzzleLeadMotionMachineRoute *, s32),
                               s16 stop_state)
{
    decrement_short_timer(route);
    route_object_draw_with_textures(route);
    if (route->active != 0) {
        route->state = update(route, 1);
        if (route->state != stop_state) {
            route->short_timer = 90;
        }
    }
}

void field_puzzle_lead_motion_machine(FieldPuzzleLeadMotionMachineRoute *route)
{
    s16 state;
    s32 ready;
    s32 timer;
    u32 raw_animation;
    u16 selected_animation;

    state = route->state;
    if ((state != 21 && field_puzzle_alert_state != 0) ||
        route->interrupt_flag == 1) {
        route->saved_state = state;
        route->state = 21;
        route->saved_animation = route->animation;
        set_animation(route, 13);
    }

    if (field_puzzle_mode != 2 || (field_puzzle_mode == 2 && field_puzzle_alert_state != 0)) {
        if (route != 0) {
            switch (route->state) {
        case 0:
        case 1:
            route->resume_state = 22;
            ready = 0;
            if (route != 0 && controller_table_nonempty(route) != 0 &&
                route_parameter_count_at_least(route, 15) != 0) {
                ready = 1;
            }
            if (ready == 0) {
                route->state = 22;
                break;
            }
            route->saved_position.x = route->position.x;
            route->saved_position.y = route->position.y;
            route->saved_position.z = route->position.z;
            route->short_timer = 90;
            route->long_timer = 300;
            route->target_rotation = route->rotation.y;
            route->state = 2;
            /* fall through */
        case 2:
            setup_target_velocity(route);
            route->state = 3;
            /* fall through */
        case 3:
            decrement_timers(route);
            route->state = field_puzzle_lead_plan_wander(route,
                                       integrate_position(route) == 0);
            if (route->short_timer <= 0) {
                route->short_timer = 90;
            }
            if (route->long_timer <= 0) {
                route->long_timer = 300;
            }
            route_object_draw_with_textures(route);
            break;

        case 4:
            stop_for_counter(route, 5);
            /* fall through */
        case 5:
            timer = route->long_timer;
            if ((s16)timer > 0) {
                timer--;
            }
            route->long_timer = timer;
            service_counter_short(route);
            route->state = 6;
            break;
        case 6:
            service_wait_both(route, field_puzzle_lead_plan_wander, 4);
            break;

        case 7:
                turn_toward(route, route->target_rotation);
                route->state = 8;
                /* fall through */
        case 8:
            ready = 1;
            if (route != 0) {
                s16 difference;
                s32 speed;

                if (route != 0) {
                    ready = 0;
                    route->rotation.y += route->angular_velocity.y;
                    speed = route->angular_velocity.y;
                    difference =
                        (s16)(route->saved_rotation.y - route->rotation.y);
                    if ((speed > 0 && difference <= 0) ||
                        (speed <= 0 && difference >= 0)) {
                        route->rotation.x = route->saved_rotation.x;
                        route->rotation.y = route->saved_rotation.y;
                        route->rotation.z = route->saved_rotation.z;
                        ready = 1;
                    }
                }
                actor_publish_collision_transform(route);
                damp_turn(route);
                service_route(route);
                if (ready != 0) {
                    route->completion = 1.0f;
                }
            }
            if (ready != 0) {
                route->state = route->resume_state;
            }
            break;

        case 9:
            setup_target_velocity(route);
            route->state = 10;
            /* fall through */
        case 10:
            decrement_short_timer(route);
            ready = integrate_position(route);
            route->state = field_puzzle_lead_plan_chase(route, ready == 0);
            if (ready != 0 && route->state != 10 && route->state != 13) {
                route->saved_position.x = route->position.x;
                route->saved_position.y = route->position.y;
                route->saved_position.z = route->position.z;
            }
            if (route->short_timer <= 0) {
                route->short_timer = 90;
            }
            route_object_draw_with_textures(route);
            break;

        case 11:
            stop_for_counter(route, 12);
            /* fall through */
        case 12:
            service_counter_short(route);
            route->state = 13;
            break;
        case 13:
            service_wait_short(route, field_puzzle_lead_plan_chase, 11);
            break;

        case 14:
            setup_target_velocity(route);
            route->state = 15;
            /* fall through */
        case 15:
            decrement_short_timer(route);
            ready = integrate_position(route);
            route->state = field_puzzle_lead_plan_approach(route, ready == 0);
            if (ready != 0 && route->state != 15 && route->state != 18) {
                route->saved_position.x = route->position.x;
                route->saved_position.y = route->position.y;
                route->saved_position.z = route->position.z;
            }
            if (route->short_timer <= 0) {
                route->short_timer = 90;
            }
            route_object_draw_with_textures(route);
            break;

        case 16:
            stop_for_counter(route, 17);
            /* fall through */
        case 17:
            service_counter_short(route);
            route->state = 18;
            break;
        case 18:
            service_wait_short(route, field_puzzle_lead_plan_approach, 16);
            break;

        case 19:
            raw_animation = route->requested_animation_byte;
            selected_animation = (u16)raw_animation;
            if (route != 0 && selected_animation != route->animation &&
                route != 0) {
                route->animation = raw_animation;
                actor_record_motion_restart(route, route->animation);
            }
            route->state = 20;
            /* fall through */
        case 20:
            route_object_draw_with_textures(route);
            if (route->active != 0) {
                route->state = field_puzzle_lead_plan_wander_fixed(route, 1);
            }
            break;

        case 21:
            route_object_draw_with_textures(route);
            if (field_puzzle_alert_state != 0) {
                return;
            }
            route->field_18C = 0.0f;
            route->state = route->saved_state;
            set_animation(route, route->saved_animation);
            return;

        case 22:
        default:
            break;
            }
        }
    } else {
        set_animation(route, 12);
        route_object_draw_with_textures(route);
    }

    route->position.y =
        (f32)(0.1 *
                  fn_80262840((f32)(3.14 *
                                     (double)route->bob_angle /
                                     180.0)) +
              route->position.y);
    route->bob_angle += 6;
    field_puzzle_slots[route->history_index].x = route->position.x;
    field_puzzle_slots[route->history_index].y = route->position.y;
    field_puzzle_slots[route->history_index].z = route->position.z;
    field_puzzle_descriptors[route->history_index].x = route->rotation.x;
    field_puzzle_descriptors[route->history_index].y = route->rotation.y;
    field_puzzle_descriptors[route->history_index].z = route->rotation.z;
}
