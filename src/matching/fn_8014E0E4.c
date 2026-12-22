typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Vec {
    float x, y, z;
} Vec;
typedef struct Pose {
    Vec position;
    int rx, ry, rz;
    u8 more[12];
} Pose;
typedef struct Params {
    int count;
    u32 values[];
} Params;
typedef struct Model {
    u8 reserved[16];
    Params *params;
} Model;
typedef struct Context Context;
typedef struct Playback {
    Context *owner;
    int timer, index, unknown, target;
    float fallback;
    int wrap;
} Playback;
typedef struct Filter {
    int enabled;
    float value, velocity, field, target, duration, damping;
} Filter;
typedef struct RouteEvents {
    u8 reserved00[0x10];
    short animation_code;
    u8 reserved12[2];
    short has_animation;
    u8 reserved16[0x0a];
    short has_override;
    u8 reserved22[0x0a];
    short has_turn;
    u8 reserved2e[6];
    int turn_angle;
    u8 reserved38[0x9f0 - 0x38];
} RouteEvents;
typedef struct Work {
    char name[4];
    int steering, route;
    Context *owner;
    Playback playback;
    float speed, acceleration, horizontal, vertical, sample, rate, frame;
    Vec last;
    u8 pad54[12];
    int rotation[3];
    float distance;
    int yaw, pitch, roll, ready;
    float tilt, duration, damping;
    Pose sample_a, sample_b, origin, head, tail;
    Filter roll_filter, pitch_filter, yaw_filter;
    u8 primary[0x40], secondary[0x40];
    RouteEvents events;
    int countdown;
    Vec velocity;
} Work;
struct Context {
    u8 pad_00[0x38];
    Pose pose;
    u8 pad_5c[0x8c];
    void *animation;
    u8 pad_ec[0x14];
    void *resource;
    u8 pad_104[0x76];
    u16 id;
    u8 pad_17c[0x4c];
    Model *model;
    u8 pad_1cc[0x18];
    u8 *aux;
    u8 pad_1e8[0x54];
    Work *work;
    u8 pad_240[0x30];
};
typedef struct Task {
    u8 pad[0x19];
    u8 phase;
    u8 reserved[10];
    Context *state;
} Task;
extern int player_ship_spawned;
extern Context *player_actor;
extern const float lbl_8034A760, lbl_8034A7D0[2];
extern Vec camera_view;
extern const char ship_leader_object_name[4];
extern void ship_route_reset_callback(void *);
extern void ship_route_callback(Context *);
extern void script_handler_install(Context *, int, void (*)(Context *));
extern int ship_entry_index_by_id(int);
extern void texture_cache_register_list(void *), actor_script_state_create(Task *), actor_script_state_free(Context *), route_task_release(Task *);
extern void *arena_allocate_counted_flagged_list0(u32, u32), *memset(void *, int, unsigned long);
extern void ship_route_owner_register(int, Context *, void *, void (*)(void *)), ship_owner_bind_matrices(int, void *, void *);
extern char *fn_8025F120(char *, const char *);
extern int script_actor_step(Context *);
extern void render_matrix_set_identity(void *), ship_actor_draw_static(Context *, void *), ship_actor_draw_animated(Context *, void *);
extern void ship_record_build_transform(void *, void *), ship_record_update_from_input(void *), ship_lane_table_sample(Pose *, int, float),
    ship_lane_sample_with_facing(Pose *, int, double);
extern float vector_length(Vec *), angle_sine_16bit(int);
extern double fn_802629B0(double, double);
extern void ship_context_apply_position_rotation(void *, Context *), ship_actor_sample_animation_into(Context *, Context *), arena_free_list0_clone(void *),
    texture_cache_release_list(void *, int);
extern void spring_value_disable_copy(Filter *), spring_value_set_numbers(Filter *, float, float, float, float, float, float),
    spring_value_enable(Filter *), spring_value_set_target(Filter *, float), spring_value_disable(Filter *);
extern float spring_value_step(Filter *);
extern void ship_object_start_route_playback(Playback *, int, int, int, int), ship_object_step_route_playback(Playback *, float);
extern void direction_to_masked_rotation(int *, Vec *), camera_task_request_shutdown(void);

static inline u32 parameter(Params *p, int index) {
    return p->count > index ? p->values[index] : 0;
}
static inline int wrap_angle(int value) {
    value &= 0xffff;
    if (value >= 0x8000)
        value = -(0x10000 - value);
    return value;
}
static inline void wrap_field(int *value) {
    *value &= 0xffff;
    if (*value >= 0x8000)
        *value = -(0x10000 - *value);
}
static inline void subtract(Vec *out, Vec *a, Vec *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float interpolate_pitch(int first, int second, float weight) {
    float delta;
    first = wrap_angle(first);
    second = wrap_angle(second);
    delta = (float)first - (float)second;
    return delta * weight + (float)second;
}

/* Ship route playback, steering filters and animation events. */
void ship_shp_task(Task *task) {
    Context *state = task->state;
    Work *w;
    Context transform;
    Vec direction, movement;
    switch (task->phase) {
    case 0:
    case 254: {
        int route = ship_entry_index_by_id(state->id);
        texture_cache_register_list(state->resource);
        state->aux = arena_allocate_counted_flagged_list0(1, 0x88);
        actor_script_state_create(task);
        script_handler_install(state, 1, ship_route_callback);
        if (player_ship_spawned == 0 && state->id == 0) {
            player_actor = state;
            task->phase = 1;
            player_ship_spawned = 1;
        } else {
            state->pose.position.x -= 100.0f;
            task->phase = 2;
        }
        w = arena_allocate_counted_flagged_list0(1, sizeof(*w));
        memset(w, 0, sizeof(*w));
        state->work = w;
        render_matrix_set_identity(w->secondary);
        w->owner = state;
        ship_route_owner_register(route, state, &w->events, ship_route_reset_callback);
        ship_owner_bind_matrices(route, w->primary, w->secondary);
        fn_8025F120(w->name, ship_leader_object_name);
        w->route = route;
        if (state->model->params->count >= 23) {
            w->steering = 1;
            w->tilt = parameter(state->model->params, 19);
            if (parameter(state->model->params, 18))
                w->tilt = -w->tilt;
            w->duration = parameter(state->model->params, 20);
            w->damping = parameter(state->model->params, 21) / 100.0f;
            w->frame = parameter(state->model->params, 22);
            /* Dreamcast retail 8C15DECA reads argument 14 here. GC eliminates the unused result. */
            {
                u32 route_arg_14 = parameter(state->model->params, 14);
                (void)route_arg_14;
            }
        } else {
            w->frame = 15.0f;
        }
        memset(&w->playback, 0, sizeof(w->playback));
        w->playback.owner = state;
        w->playback.target = -1;
        w->playback.index = -1;
        w->playback.index = 0;
        ship_object_start_route_playback(&w->playback, 0, 1, 1, 10);
        break;
    }
    case 1:
        task->phase = 2;
        /* Fall through to the first active update. */
    case 2:
        w = state->work;
        if (script_actor_step(task->state) == 1) {
            render_matrix_set_identity(w->secondary);
            ship_context_apply_position_rotation(w->secondary, state);
        } else {
            float distance, span;
            short event;
            int clip, duration;
            if (!*(u32 *)(state->aux + 0x84))
                break;
            if (!w->ready && w->steering) {
                ship_lane_sample_with_facing(&state->pose, w->route, lbl_8034A760);
                spring_value_disable_copy(&w->roll_filter);
                spring_value_set_numbers(&w->roll_filter, state->pose.rz, 0, 0, state->pose.rz, w->duration,
                            w->damping);
                spring_value_enable(&w->roll_filter);
                spring_value_disable_copy(&w->yaw_filter);
                spring_value_set_numbers(&w->yaw_filter, state->pose.ry, 0, 0, state->pose.ry, 2.5f, 0.93f);
                spring_value_enable(&w->yaw_filter);
                spring_value_disable_copy(&w->pitch_filter);
                spring_value_set_numbers(&w->pitch_filter, state->pose.rx, 0, 0, state->pose.rx, w->duration,
                            w->damping);
                spring_value_enable(&w->pitch_filter);
            }
            if (state->animation) {
                double scale = 0.25;
                double speed = w->speed;
                double difference = speed - 2.0;
                float rate = difference * scale + 1.0;
                ship_object_step_route_playback(&w->playback, rate);
                ship_actor_draw_animated(state, w->primary);
            } else {
                ship_actor_draw_static(state, w->primary);
            }
            clip = -1;
            duration = 0;
            ship_record_build_transform(&w->events, w->primary);
            ship_record_update_from_input(&w->events);
            if (w->events.has_animation) {
                event = w->events.animation_code;
                switch (event) {
                case 0:
                    state->animation = 0;
                    clip = -1;
                    duration = 5;
                    break;
                case 1:
                    clip = 0;
                    duration = 5;
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                    break;
                }
            }
            if (w->events.has_turn) {
                int angle = w->events.turn_angle;
                if (angle >= -0x2aaa && angle <= 0x2aaa)
                    clip = 10;
                if (angle > 0x2aaa)
                    clip = 12;
                if (angle < -0x2aaa)
                    clip = 14;
                duration = 15;
            }
            if (w->events.has_override) {
                clip = 20;
                duration = 20;
            }
            if (clip != -1)
                ship_object_start_route_playback(&w->playback, clip, 1, 0, duration);
            ship_lane_table_sample(&state->pose, w->route, 0);
            ship_lane_table_sample(&w->origin, w->route, 1);
            ship_lane_table_sample(&w->head, w->route, 0);
            ship_lane_table_sample(&w->tail, w->route, -1);
            ship_lane_table_sample(&w->sample_a, w->route, w->frame);
            ship_lane_table_sample(&w->sample_b, w->route, w->frame - 1.0);
            wrap_field(&state->pose.rx);
            wrap_field(&state->pose.ry);
            wrap_field(&state->pose.rz);
            subtract(&w->velocity, &w->head.position, &w->tail.position);
            distance = vector_length(&w->velocity);
            w->acceleration = 29.0f * w->acceleration / 30.0f + (distance - w->speed) / 30.0f;
            w->speed = distance;
            direction.x = w->head.position.x - w->tail.position.x;
            direction.y = 0;
            direction.z = w->head.position.z - w->tail.position.z;
            w->horizontal = vector_length(&direction);
            w->vertical = w->head.position.y - w->tail.position.y;
            subtract(&direction, &w->sample_a.position, &w->sample_b.position);
            span = vector_length(&direction);
            if (w->ready)
                w->rate = 29.0f * w->rate / 30.0f + (span - w->sample) / 30.0f;
            else
                w->rate = 0;
            w->sample = span;
            if (w->steering) {
                int yaw = wrap_angle(state->pose.ry);
                int delta;
                float angle;
                wrap_field(&w->tail.ry);
                delta = wrap_angle(yaw - w->tail.ry);
                angle = (float)fn_802629B0(30.0f * (distance * angle_sine_16bit(delta * 30)), 5.0);
                spring_value_set_target(&w->roll_filter, (w->tilt / 90.0f) * (int)(10430.380859375f * angle));
                state->pose.rz += wrap_angle((int)spring_value_step(&w->roll_filter));
                spring_value_set_target(&w->yaw_filter, wrap_angle(w->sample_a.ry));
                state->pose.ry = wrap_angle((int)spring_value_step(&w->yaw_filter));
                spring_value_set_target(&w->pitch_filter,
                            interpolate_pitch(w->sample_a.rx, w->head.rx, lbl_8034A7D0[0]));
                state->pose.rx = wrap_angle((int)spring_value_step(&w->pitch_filter));
            }
            render_matrix_set_identity(w->secondary);
            ship_context_apply_position_rotation(w->secondary, state);
            if (state->animation) {
                ship_actor_sample_animation_into(state, &transform);
                ship_context_apply_position_rotation(w->secondary, &transform);
            }
            render_matrix_set_identity(w->primary);
            ship_context_apply_position_rotation(w->primary, state);
        }
        movement.x = state->pose.position.x - w->last.x;
        movement.y = 0;
        movement.z = state->pose.position.z - w->last.z;
        w->distance = vector_length(&movement);
        subtract(&movement, &w->last, &camera_view);
        direction_to_masked_rotation(w->rotation, &movement);
        w->last.x = state->pose.position.x;
        w->last.y = state->pose.position.y;
        w->last.z = state->pose.position.z;
        w->rotation[2] -= state->pose.rz;
        w->rotation[2] = wrap_angle(w->rotation[2]);
        w->roll = w->rotation[2];
        w->rotation[0] -= state->pose.rx;
        w->rotation[0] = wrap_angle(w->rotation[0]);
        w->pitch = w->rotation[0];
        w->rotation[1] -= state->pose.ry;
        w->rotation[1] = wrap_angle(w->rotation[1]);
        w->yaw = w->rotation[1];
        w->ready = 1;
        if (w->countdown)
            w->countdown--;
        break;
    case 255:
        w = state->work;
        spring_value_disable(&w->roll_filter);
        spring_value_disable(&w->yaw_filter);
        spring_value_disable(&w->pitch_filter);
        arena_free_list0_clone(w);
        state->work = 0;
        arena_free_list0_clone(state->aux);
        if (!state->id) {
            camera_task_request_shutdown();
            player_ship_spawned = 0;
        }
        actor_script_state_free(task->state);
        if (state->resource)
            texture_cache_release_list(state->resource, 0);
        route_task_release(task);
        break;
    }
}
