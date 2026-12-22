/* shuttle_actor_machine: per-frame update of a character that walks back and forth
 * between its controller's position and a point offset from it, stopping to
 * play a random idle selection, waiting when the way is blocked and turning
 * round at each end. `state` selects the phase; several phases fall through.
 *
 * The helpers below follow the layering retail's register assignment shows:
 * the walk step and the turn update are called directly from the state switch,
 * while the route test, the random selection, the side choice and the target
 * and facing updates are each reached through one more call level. */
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

typedef struct Angles {
    s32 x;
    s32 y;
    s32 z;
} Angles;

typedef struct RouteState {
    u8 gap_00[0x2C];
    u32 distance;
    u8 gap_30[8];
    u32 service;
} RouteState;

typedef struct RouteTable {
    u32 count;
    u32 entries[1];
} RouteTable;

typedef struct Controller {
    u8 gap_00[0x10];
    RouteState *state;
    u8 gap_14[8];
    RouteTable *table;
    u8 gap_20[0x24];
    Vec3 position;
} Controller;

typedef struct Owner {
    u8 gap_00[0x38];
    Vec3 position;
    Angles rotation;
    u8 gap_50[0xC];
    Vec3 velocity;
    u8 gap_68[4];
    s32 angular_step;
    u8 gap_70[0x78];
    u32 selected_value;
    u8 gap_EC[4];
    u32 previous_value;
    u8 gap_F4[0x10];
    Vec3 target;
    Angles target_rotation;
    u8 gap_11C[0x48];
    f32 speed;
    s16 state;
    u8 gap_16A[6];
    u16 selected;
    u16 requested;
    u8 gap_174[0xC];
    s32 wait;
    u8 gap_184[8];
    f32 progress;
    f32 rate;
    u8 gap_194[4];
    s32 ready;
    s32 phase;
    f32 previous_progress;
    f32 elapsed;
    u8 gap_1A8[0x10];
    void *collision;
    void *resource;
    u8 gap_1C0[8];
    Controller *controller;
    u8 gap_1CC[0x32];
    s16 timer;
    u8 gap_200[0x1C];
    u8 idle_id;
    u8 mode;
    u8 gap_21E[0x36];
    f32 turn_rate;
} Owner;

extern const f32 lbl_80349A28;
extern const f32 lbl_80349A2C;
extern const f32 lbl_80349A38;
extern const f32 lbl_80349A50;
extern const f32 lbl_80349A5C;
extern Vec3 route_actor_offset_vector;
extern Vec3 route_actor_move_probe_step;
extern Vec3 route_actor_probe_offset;

extern s32 controller_table_nonempty(Owner *);
extern s32 route_parameter_count_at_least(Owner *, u32);
extern void actor_record_motion_restart(Owner *, u32);
extern void actor_record_rotation_angles(Owner *, Angles *);
extern void record_rotate_point_by_angles(Vec3 *, Vec3 *, s32, s32, s32);
extern s32 route_actor_probe_move(Owner *, Angles *, Vec3 *);
extern void follower_place_beside_ship(Owner *);
extern void route_object_draw_with_textures(Owner *);
extern void route_object_draw_by_state(Owner *);
extern void menu_rotate_length_vector(Angles *, Vec3 *, f32);
extern s32 game_rand(void);
extern u32 fn_8025A1A4(f32);
extern void actor_publish_collision_transform(Owner *);
extern s32 point_is_behind_direction_xz(Vec3 *, Vec3 *, Vec3 *);
extern s32 points_within_xz_distance(Vec3 *, Vec3 *, f32);
extern s32 ground_floor_position(Vec3 *, void *);
extern s32 route_actor_probe_allows(Owner *, u8);
extern u32 actor_record_motion_entry(Owner *, u32);
extern void route_object_clear_draw_state(Owner *);
extern void record_rotation_between_points(const Vec3 *, const Vec3 *, Angles *);
extern void route_actor_begin_height_move(Owner *, s32, s32, f32 *);
extern f32 points_distance_xz(Vec3 *, Vec3 *);
extern void route_object_draw_plain_wrapped(Owner *);

static inline void set_selection(Owner *o, u8 id)
{
    if (o != 0 && id != o->selected) {
        if (o != 0) {
            o->selected = id;
            actor_record_motion_restart(o, o->selected);
        }
    }
}

static inline void apply_selection(Owner *o, u16 id)
{
    if (o != 0) {
        o->selected = id;
        actor_record_motion_restart(o, o->selected);
    }
}

static inline s32 path_clear(Owner *o, Angles *angles, f32 speed)
{
    s32 clear = 0;

    if (o != 0) {
        route_actor_move_probe_step.z = speed;
        if (route_actor_probe_move(o, angles, &route_actor_move_probe_step)) {
            clear = 1;
        }
    }
    return clear;
}

static inline void update_collision(Vec3 *position, void *collision)
{
    if (position != 0 && collision != 0) {
        ground_floor_position(position, collision);
    }
}

static inline void stop_and_select(Owner *o, u8 id)
{
    if (o != 0) {
        o->velocity.x = lbl_80349A28;
        o->velocity.y = lbl_80349A28;
        o->velocity.z = lbl_80349A28;
        set_selection(o, id);
    }
}

static inline void service(Owner *o)
{
    if (o != 0) {
        if (route_parameter_count_at_least(o, 14) && o->controller->state->service == 0) {
            if (o != 0) {
                follower_place_beside_ship(o);
                route_object_draw_with_textures(o);
            }
        } else if (o != 0) {
            follower_place_beside_ship(o);
            route_object_draw_by_state(o);
        }
    }
}

static inline void tick(Owner *o)
{
    s16 t = o->timer;

    if (t > 0) {
        --t;
    }
    o->timer = t;
}

/* The point `distance` ahead of the controller along `angles`, on the ground plane. */
static inline void offset_point(Vec3 *out, Owner *o, Angles *angles)
{
    Controller *c = o->controller;
    f32 distance = lbl_80349A5C * (f32)c->state->distance;
    Vec3 offset;

    if (angles != 0) {
        route_actor_offset_vector.z = distance;
        record_rotate_point_by_angles(&route_actor_offset_vector, &offset, angles->x, angles->y, angles->z);
        out->x = c->position.x + offset.x;
        out->y = lbl_80349A28;
        out->z = c->position.z + offset.z;
    }
}

/* Side 1 is the controller's own position; side 0 is the offset point. */
static inline void make_target(Owner *o, char mode, Vec3 *out)
{
    if (o != 0) {
        if (!route_parameter_count_at_least(o, 14)) {
            out->x = o->position.x;
            out->y = o->position.y;
            out->z = o->position.z;
        } else if (mode == 1) {
            out->x = o->controller->position.x;
            out->y = o->controller->position.y;
            out->z = o->controller->position.z;
        } else {
            Angles angles;

            actor_record_rotation_angles(o, &angles);
            offset_point(out, o, &angles);
        }
    }
}

static inline void set_target(Owner *o, char mode)
{
    if (o != 0) {
        make_target(o, mode, &o->target);
    }
}

static inline void reset_target(Owner *o)
{
    set_target(o, o->mode);
}

static inline s32 heading_clear(Owner *o, u8 mode)
{
    Angles angles;

    actor_record_rotation_angles(o, &angles);
    angles.y += (u32)mode << 15;
    return path_clear(o, &angles, o->speed);
}

static inline s32 route_ready(Owner *o)
{
    s32 ready = 0;
    u8 mode = o->mode;

    if (o != 0 && o->controller != 0) {
        if (heading_clear(o, mode)) {
            ready = 1;
        }
    }
    return ready;
}

static inline s32 route_blocked(Owner *o)
{
    return !route_ready(o);
}

/* The side to walk to next: the other one unless the character is already
 * there, 2 when there is no owner. */
static inline u8 next_side(Owner *o, char mode)
{
    u8 chosen = 2;

    if (o != 0) {
        Vec3 target;
        u8 next = !mode;

        make_target(o, next, &target);
        if (points_within_xz_distance(&o->position, &target, o->speed * lbl_80349A38) == 0) {
            chosen = next;
        } else {
            chosen = mode;
        }
    }
    return chosen;
}

static inline u8 choose_side(Owner *o)
{
    return next_side(o, o->mode);
}

static inline void face_controller(const Owner *o, Angles *angles)
{
    if (o != 0 && o->controller != 0 && angles != 0) {
        record_rotation_between_points(&o->position, &o->controller->position, angles);
    }
}

static inline void face_side(Owner *o, char mode)
{
    if (o != 0 && o->controller != 0) {
        Angles angles;

        if (mode == 1) {
            face_controller(o, &angles);
        } else {
            Vec3 target;

            make_target(o, mode, &target);
            record_rotation_between_points(&o->position, &target, &angles);
        }
        route_actor_begin_height_move(o, angles.y, 0x888, &o->turn_rate);
    }
}

static inline void face_current_side(Owner *o)
{
    face_side(o, o->mode);
}

/* One time in two, picks at random among the entries present in the
 * controller's table from index `first` (at most five); 0 when none. */
static inline u8 random_selection(Owner *o, s32 first)
{
    u8 id;
    u8 *list;
    s32 last;
    u32 count;
    u8 result;
    u8 choices[5];

    result = 0;
    if (lbl_80349A50 * (f32)game_rand() < lbl_80349A38) {
        result = 0;
        if (controller_table_nonempty(o)) {
            count = 0;
            if (controller_table_nonempty(o)) {
                s32 limit = (s32)(o->controller->table->count - first);
                s32 available = limit > 5 ? 5 : limit;

                if (available > 0) {
                    last = available + first - 1;
                    list = choices;
                    for (id = first, count = 0; id <= last; id++) {
                        if (o->controller->table->entries[id] != 0) {
                            list[count++] = id;
                        }
                    }
                }
            }
            if (count != 0) {
                result = choices[fn_8025A1A4((f32)count * (lbl_80349A50 * (f32)game_rand()))];
            }
        }
    }
    return result;
}

static inline u8 idle_selection(Owner *o)
{
    return random_selection(o, 40);
}

static inline u8 arrival_selection(Owner *o)
{
    return random_selection(o, 45);
}

static inline void turn_to(Owner *o, u8 chosen, s16 lost)
{
    if (chosen == 2) {
        o->state = lost;
    } else if (o->mode == chosen) {
        o->timer = 90;
        o->state = 1;
    } else {
        set_selection(o, (u8)o->requested);
        o->mode = chosen;
        o->state = 8;
    }
}

/* Advances by the velocity; a blocked move is undone. */
static inline void step(Owner *o, s32 *moved)
{
    f32 x;
    f32 z;
    f32 y;

    x = o->position.x;
    y = o->position.y;
    z = o->position.z;
    o->position.x += o->velocity.x;
    o->position.y += o->velocity.y;
    o->position.z += o->velocity.z;
    actor_publish_collision_transform(o);
    *moved = route_actor_probe_move(o, &o->rotation, &route_actor_probe_offset);
    if (!*moved) {
        o->position.x = x;
        o->position.y = y;
        o->position.z = z;
        actor_publish_collision_transform(o);
    }
}

static inline s32 try_move(Owner *o)
{
    s32 clear = 0;

    if (o != 0) {
        step(o, &clear);
    }
    return clear;
}

/* Turns toward the target rotation, easing the step each frame; `*done` is
 * set once the target is reached, and the saved turn rate is then applied. */
static inline void update_turn(Owner *o, s32 *done)
{
    f32 rate = o->turn_rate;

    if (o != 0) {
        if (o != 0) {
            s16 difference;
            s32 step;

            *done = 0;
            o->rotation.y += o->angular_step;
            step = o->angular_step;
            difference = o->target_rotation.y - o->rotation.y;
            if ((step > 0 && difference <= 0) || (step <= 0 && difference >= 0)) {
                o->rotation.x = o->target_rotation.x;
                *done = 1;
                o->rotation.y = o->target_rotation.y;
                o->rotation.z = o->target_rotation.z;
            }
        }
        actor_publish_collision_transform(o);
        if (o != 0 && o->angular_step != 0) {
            s32 step = o->angular_step;
            s32 next = (s32)-(lbl_80349A2C * (f32)step - (f32)step);

            if (next == 0) {
                next = step;
            }
            o->angular_step = next;
        }
        service(o);
        if (*done) {
            o->rate = rate;
        }
    }
}

void shuttle_actor_machine(Owner *arg)
{
    Owner *o = arg;

    if (o == 0) {
        return;
    }
    switch (o->state) {
    case 0: {
        s32 valid = o != 0 && controller_table_nonempty(o) && route_parameter_count_at_least(o, 14);

        if (!valid) {
            o->state = 10;
            break;
        }
        apply_selection(o, o->requested & 0xFF);
        o->timer = 90;
        o->mode = 0;
        reset_target(o);
        o->state = 1;
    }
    case 1: {
        if (route_blocked(o)) {
            service(o);
            o->state = 3;
            break;
        }
        if (o != 0 && &o->rotation != 0) {
            menu_rotate_length_vector(&o->rotation, &o->velocity, o->speed);
            o->velocity.y = lbl_80349A28;
        }
        set_selection(o, (u8)o->requested);
        o->state = 2;
    }
    case 2: {
        u8 id;

        tick(o);
        if (o->timer <= 0 && (id = idle_selection(o)) != 0) {
            stop_and_select(o, id);
            o->state = 6;
        } else {
            if (!try_move(o)) {
                o->state = 3;
            } else if (point_is_behind_direction_xz(&o->position, &o->target, &o->velocity)) {
                if (o->mode == 0) {
                    o->mode = 1;
                } else {
                    o->mode = 0;
                    if (points_within_xz_distance(&o->position, &o->controller->position, o->speed * lbl_80349A38)) {
                        o->position.x = o->controller->position.x;
                        o->position.y = o->controller->position.y;
                        o->position.z = o->controller->position.z;
                    }
                }
                o->state = 8;
            }
        }
        update_collision(&o->position, o->collision);
        if (o->timer <= 0) {
            o->timer = 90;
        }
        service(o);
        break;
    }
    case 3: {
        u8 id = 1;

        if (o != 0) {
            id = o->idle_id;
        }
        set_selection(o, id);
        o->velocity.x = lbl_80349A28;
        o->velocity.y = lbl_80349A28;
        o->velocity.z = lbl_80349A28;
        o->wait = 90;
        o->state = 4;
    }
    case 4: {
        s32 wait;

        service(o);
        tick(o);
        wait = o->wait;
        if (wait > 0) {
            --wait;
        }
        o->wait = wait;
        if (wait <= 0) {
            o->ready = 0;
            o->state = 5;
        }
        break;
    }
    case 5: {
        u8 id;
        u8 chosen;

        service(o);
        tick(o);
        if (!o->ready) {
            break;
        }
        if (o->timer <= 0 && (id = idle_selection(o)) != 0) {
            stop_and_select(o, id);
            o->state = 6;
            break;
        }
        chosen = choose_side(o);
        if (chosen == 2) {
            o->state = 10;
            break;
        }
        if (o->mode == chosen) {
            o->timer = 90;
            o->state = 1;
            break;
        }
        set_selection(o, (u8)o->requested);
        o->mode = chosen;
        o->state = 8;
        break;
    }
    case 6: {
        u8 id;

        service(o);
        tick(o);
        if (!o->ready) {
            break;
        }
        if (o->timer <= 0 && (id = idle_selection(o)) != 0) {
            stop_and_select(o, id);
            break;
        }
        {
            s32 next = route_actor_probe_allows(o, o->mode);

            turn_to(o, next, 3);
        }
        break;
    }
    case 7: {
        s32 valid = o != 0 && controller_table_nonempty(o) && route_parameter_count_at_least(o, 14);
        u8 id;

        if (!valid) {
            o->state = 10;
            break;
        }
        id = 1;
        if (o != 0) {
            id = o->idle_id;
        }
        if (o != 0) {
            if (id != o->selected) {
                o->selected = id;
                o->progress = lbl_80349A28;
                o->elapsed = lbl_80349A28;
                o->ready = 0;
                o->phase = 0;
                o->selected_value = actor_record_motion_entry(o, id);
            }
            if (o != 0) {
                if (o->previous_value == o->selected_value) {
                    o->progress = o->previous_progress;
                } else if (!route_parameter_count_at_least(o, 14) || o->controller->state->service != 0) {
                    route_object_clear_draw_state(o);
                }
            }
        }
        o->timer = 90;
        o->state = 8;
    }
    case 8:
        face_current_side(o);
        o->state = 9;
    case 9: {
        s32 done = 1;

        update_turn(o, &done);
        if (done) {
            u8 id;

            reset_target(o);
            points_distance_xz(&o->position, &o->target);
            if (o->mode == 0 && points_within_xz_distance(&o->position, &o->controller->position, o->speed * lbl_80349A38)) {
                id = arrival_selection(o);
                if (id == 0) {
                    o->state = 1;
                } else {
                    set_selection(o, id);
                    o->state = 6;
                }
            } else {
                o->state = 1;
            }
        }
        break;
    }
    case 10:
    default:
        if (o != 0) {
            controller_table_nonempty(o);
            route_parameter_count_at_least(o, 14);
            if (o != 0) {
                follower_place_beside_ship(o);
                route_object_draw_plain_wrapped(o);
            }
        }
        break;
    }
}
