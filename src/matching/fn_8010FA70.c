/* ship_route_follower: ship/route follower state machine (states 0,1,3,4,5).
 * Partial retail layouts derived from this function and accepted neighbours;
 * opaque arrays are unmodelled object bytes, not stack shaping. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct Link {
    u8 pad_00[0x24];
    Actor *actor;
} Link;

/* Count-prefixed parameter list (see carried_object_route_task). */
typedef struct ParamList {
    s32 count;
    s32 values[0x27];
} ParamList;

typedef struct ParamGroup {
    u8 pad_00[0x10];
    ParamList *primary;
    u8 pad_14[8];
    ParamList *parameters;
} ParamGroup;

typedef struct Query {
    u32 pad_00;
    u32 busy;
    u32 identifier;
    u8 pad_0C[6];
    u16 type;
    u8 pad_14[4];
    Vec3 *position;
    u32 pad_1C;
    s32 *rotation;
} Query;

typedef struct QueryHolder {
    u8 pad_00[0x14];
    Query *query;
} QueryHolder;

typedef struct Collision {
    u8 pad_00[0x28];
    u16 first;
    u16 second;
} Collision;

typedef struct MoveRequest {
    Vec3 position;
    u8 pad_0C[12];
    f32 speed;
    s32 animation;
    s32 resource;
    f32 rate;
    s32 selector;
    u32 continuation;
} MoveRequest;

typedef struct Listener {
    u8 pad_00[0x10];
    Vec3 position;
    u8 pad_1C[4];
    s32 field_20;
} Listener;

struct Actor {
    u8 pad_000[0x38];
    Vec3 position;
    s32 rotation_x;
    s32 heading;
    s32 rotation_z;
    u8 pad_050[0xB4];
    Vec3 query_position;
    u8 pad_110[0x60];
    u16 action;
    u16 state;
    u8 pad_174[0x1C];
    f32 speed;
    u8 pad_194[4];
    s32 changed;
    s32 mode;
    u8 pad_1A0[8];
    f32 blend;
    u8 pad_1AC[0xC];
    Collision *collision;
    void *spatial;
    u8 pad_1C0[4];
    QueryHolder *query_holder;
    ParamGroup *params;
    u8 pad_1CC[0x20];
    s8 effect_active;
    u8 pad_1ED[0x4F];
    u32 effect;
    u8 pad_240[0xC];
    f32 angle_step;
    f32 move_step;
    f32 fall_step;
    f32 follow_step;
    Link *lower;
    Link *upper;
};

extern Query *selected_stop_volume;
extern Actor *player_actor;
extern Listener live_camera;
extern u32 event_flag_bits[];
extern s8 move_sound_last_effect;
extern s8 move_sound_last_variant;
extern char field_scripts_constants[];
extern const f32 lbl_80349DC4;

extern double __fabs(double);
extern void player_object_draw_with_follower(Actor *actor);
extern void camera_set_enabled(s32 enabled);
extern s32 script_object_queue_path_follow(u32 identifier, s32 count, const MoveRequest *request, ...);
extern s32 script_object_queue_tag0a(u32 identifier, const Vec3 *rotation, u32 frames, u32 mode,
                       u32 resource, s32 duration);
extern s32 script_task_queue_tag0d(u32 identifier);
extern Link *field_record_spawned_object(u32 key);
extern void debug_print_compiled_out(const char *format, ...);
extern void actor_note_selected_change(s32 event, Actor *actor);
extern s32 stick_sector_relative_to_actor(Actor *actor, s32 value);
extern Query *ship_stop_find_ahead(Actor *actor, void *spatial, s32 heading, s32 flags);
extern s32 actor_floor_ahead_test(s32 heading, Actor *target);
extern void sound_request_stop_by_id(u32 handle);
extern u32 sound_effect_play(s32 priority, s8 index, s8 variant);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, const Vec3 *input, Vec3 *output);
extern s32 ground_floor_position_unless_barred(Vec3 *position, Collision *collision);
extern void collision_list_update_world(void *resource);
extern f32 geometry_points_distance(const Vec3 *first, const Vec3 *second);
extern f32 math_signed_sqrt(double value);
extern void fade_wave_primary_start_bounded(s32 channel, s32 kind, f32 value, f32 limit);

static inline s32 param(ParamList *list, s32 index)
{
    return list->count > index ? list->values[index] : 0;
}

static inline void move_to_query(Query *query, u32 selector)
{
    MoveRequest request;
    f32 z = query->position->z;
    f32 y = query->position->y;
    f32 x = query->position->x;

    request.position.x = x;
    request.position.y = y;
    request.position.z = z;
    request.speed = 0.7f;
    request.animation = 2;
    request.resource = 0x7FFFFFFF;
    request.rate = 1.0f;
    request.selector = selector;
    request.continuation = 1;
    script_object_queue_path_follow(0xFFFF, 1, &request);
}

static inline void turn_to(s32 heading)
{
    Vec3 rotation;

    rotation.x = 0.0f;
    rotation.y = (f32)(s32)(u16)heading * 0.0054931640625f;
    rotation.z = 0.0f;
    script_object_queue_tag0a(0xFFFF, &rotation, 5, 2, 0x7FFFFFFF, 200);
}

static inline void stop_effect(void)
{
    Actor *active = player_actor;

    if (active->effect_active == 1) {
        sound_request_stop_by_id(active->effect);
        active->effect_active = 0;
    }
}

static inline void clear_flag(s32 bit)
{
    event_flag_bits[(u32)bit >> 5] &= ~(1 << (bit & 0x1F));
}

static inline void set_flag(s32 bit)
{
    event_flag_bits[(u32)bit >> 5] |= 1 << (bit & 0x1F);
}

static inline s32 test_flag(s32 bit)
{
    return event_flag_bits[(u32)bit >> 5] & (1 << (bit & 0x1F));
}

/* Clear a position flag, then set it again when the ship is within 2 units
 * of the recorded point (or when the flag is still set after the query). */
static inline void update_position_flag(Actor *ship, s32 flag_index, s32 point_index,
                                        Vec3 *point)
{
    s32 flag = param(ship->params->primary, flag_index);

    if (flag != -1) {
        clear_flag(flag);
        point->x = (f32)param(ship->params->primary, point_index);
        point->y = (f32)param(ship->params->primary, point_index + 1);
        point->z = (f32)param(ship->params->primary, point_index + 2);
        if (geometry_points_distance(point, &ship->position) <= 2.0f || test_flag(flag)) {
            set_flag(flag);
        }
    }
}

/* Same body as falling_object_task's distance-attenuated rumble helper. */
static inline void play_distance_effect(Actor *source, f32 scale, f32 limit)
{
    f32 distance;

    if (source != 0) {
        distance = geometry_points_distance(&source->position, &live_camera.position);
        if (distance > 1.0f) {
            scale /= math_signed_sqrt(distance);
        }
    }
    scale = (f32)__fabs(scale);
    fade_wave_primary_start_bounded(0, 2, scale > lbl_80349DC4 ? lbl_80349DC4 : scale, limit);
}

void ship_route_follower(Actor *self)
{
    char *messages = field_scripts_constants;

    self->speed = 1.0f;
    self->blend = 0.2f;
    player_object_draw_with_follower(self);

    switch (self->state) {
    case 0:
        self->effect_active = 0;
        camera_set_enabled(0);
        move_to_query(selected_stop_volume, selected_stop_volume->identifier);
        if ((f32)__fabs((f32)((u16)selected_stop_volume->rotation[1] - (u16)self->heading)) >
            24576.0f) {
            turn_to(selected_stop_volume->rotation[1] + 0x8000);
        } else {
            turn_to(selected_stop_volume->rotation[1]);
        }
        script_task_queue_tag0d(0xFFFF);
        if ((self->upper = field_record_spawned_object(selected_stop_volume->identifier)) == 0) {
            debug_print_compiled_out(messages + 0x30);
        }
        if ((self->lower = field_record_spawned_object(
                 param(self->upper->actor->params->primary, 8))) == 0) {
            debug_print_compiled_out(messages + 0xC);
        }
        actor_note_selected_change(0x25, self);
        self->state = 1;
        break;

    case 1: {
        s32 direction = stick_sector_relative_to_actor(self, live_camera.field_20);

        if (direction == 0) {
            if ((self->query_holder->query =
                     ship_stop_find_ahead(self, self->spatial, self->heading, 0)) != 0) {
                selected_stop_volume = self->query_holder->query;
                if (selected_stop_volume->type == 0x28) {
                    self->action = 0x15;
                    self->state = 0;
                } else if (selected_stop_volume->type == 0x14 && selected_stop_volume->busy == 0) {
                    move_to_query(selected_stop_volume, selected_stop_volume->identifier);
                    script_task_queue_tag0d(0xFFFF);
                    self->state = 5;
                }
            } else if (actor_floor_ahead_test(self->heading, self->lower->actor) == 1) {
                actor_note_selected_change(0x26, self);
                self->state = 3;
            }
        } else if (direction == 1 || direction == 3) {
            if ((self->query_holder->query =
                     ship_stop_find_ahead(self, self->spatial,
                                 self->heading + (direction == 1 ? -0x4000 : 0x4000),
                                 0)) != 0) {
                selected_stop_volume = self->query_holder->query;
                if (selected_stop_volume->type == 0x28) {
                    self->action = 0x15;
                    self->state = 0;
                } else if (selected_stop_volume->type == 0x14 && selected_stop_volume->busy == 0) {
                    move_to_query(selected_stop_volume, selected_stop_volume->identifier);
                    script_task_queue_tag0d(0xFFFF);
                    self->state = 5;
                }
            }
        } else if (direction == 2) {
            turn_to(self->heading + 0x8000);
            script_task_queue_tag0d(0xFFFF);
        }
        break;
    }

    case 3: {
        u32 *timing = (u32 *)param(self->params->parameters, 0x26);
        s32 extra = self->mode != 1 ? 5 : 0;
        Actor *active;
        s32 replace_sound;
        s8 playing;

        self->angle_step = 114.59158325195312f / (f32)(timing[1] + extra);
        self->move_step = 24.0f / (f32)(timing[1] + extra);
        self->fall_step = 1.5f;
        self->follow_step = 1.5f;
        if ((f32)__fabs((f32)((u16)self->heading - (u16)self->upper->actor->heading)) >
            16384.0f) {
            self->angle_step = -self->angle_step;
        }
        if (actor_floor_ahead_test(self->heading, self->lower->actor) != 1) {
            self->state = 1;
            actor_note_selected_change(0x25, self);
            return;
        }

        active = player_actor;
        replace_sound = 1;
        if (move_sound_last_effect == 5 && move_sound_last_variant == 2) {
            replace_sound = 0;
        }
        playing = active->effect_active;
        if (playing != 1 || replace_sound != 0) {
            if (playing == 1 && replace_sound != 0 && playing == 1) {
                sound_request_stop_by_id(active->effect);
                active->effect_active = 0;
            }
            active->effect = sound_effect_play(0xF, 5, 2);
            move_sound_last_effect = 5;
            move_sound_last_variant = 2;
            active->effect_active = 1;
        }
        self->state = 4;
    }
        /* fall through */
    case 4: {
        f32 matrix[4][4];
        Vec3 input;
        Vec3 output;
        Vec3 point;
        Actor *lower;
        Actor *upper;
        f32 floor;
        f32 next_y;

        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, 0, self->heading, 0);
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = self->move_step;
        render_matrix_transform_point(matrix, &input, &output);

        lower = self->lower->actor;
        lower->rotation_x -= (s32)(182.04444885253906f * self->angle_step);
        lower->query_position.x += output.x;
        lower->query_position.y = lower->position.y + output.y;
        lower->query_position.z += output.z;
        input.x = lower->query_position.x;
        input.y = lower->query_position.y;
        input.z = lower->query_position.z;
        lower->collision->first = 0xFFFF;
        lower->collision->second = 0xFFFF;
        if (ground_floor_position_unless_barred(&lower->query_position, lower->collision) != 1) {
            debug_print_compiled_out(messages + 0x54);
        }

        lower->position.x = lower->query_position.x;
        floor = 12.0f + lower->query_position.y;
        next_y = lower->position.y - self->fall_step;
        if (next_y > floor) {
            lower->position.y = next_y;
            self->fall_step += 1.5f;
        } else {
            if (self->fall_step != 1.5f) {
                self->fall_step = 1.5f;
                sound_effect_play(0xF, 5, 4);
                play_distance_effect(self, 50.0f, 0.9f);
            }
            lower->position.y = 12.0f + lower->query_position.y;
        }
        lower->position.z = lower->query_position.z;
        collision_list_update_world(lower->spatial);

        upper = self->upper->actor;
        upper->position.x = lower->position.x;
        upper->position.y = lower->position.y + 12.0f;
        upper->position.z = lower->position.z;
        collision_list_update_world(upper->spatial);

        self->position.x = lower->position.x;
        if (self->position.y - self->follow_step > lower->position.y + 12.0f) {
            self->position.y -= 1.5f + self->follow_step;
            self->follow_step += 1.5f;
        } else {
            self->position.y = lower->position.y + 12.0f;
        }
        self->position.z = lower->position.z;

        if (self->changed != 1) {
            return;
        }
        if (self->position.y != lower->position.y + 12.0f) {
            self->position.y = lower->position.y + 12.0f;
        }

        if (stick_sector_relative_to_actor(self, live_camera.field_20) != 0) {
            self->state = 1;
            actor_note_selected_change(0x25, self);
            stop_effect();
        } else {
            if ((self->query_holder->query =
                     ship_stop_find_ahead(self, self->spatial, self->heading, 0)) != 0) {
                selected_stop_volume = self->query_holder->query;
                if (selected_stop_volume->type == 0x28) {
                    self->action = 0x15;
                    self->state = 0;
                    sound_effect_play(0xF, 5, 3);
                } else if (selected_stop_volume->type == 0x14) {
                    if (selected_stop_volume->busy == 0) {
                        move_to_query(selected_stop_volume, self->collision->second);
                        script_task_queue_tag0d(0xFFFF);
                        self->state = 5;
                    } else {
                        self->state = 1;
                        actor_note_selected_change(0x25, self);
                    }
                    sound_effect_play(0xF, 5, 3);
                } else {
                    self->state = 1;
                    actor_note_selected_change(0x25, self);
                }
                stop_effect();
            } else {
                actor_note_selected_change(0x26, self);
                self->state = 3;
            }
        }

        update_position_flag(lower, 0xB, 8, &point);
        update_position_flag(lower, 0x10, 0xD, &point);
        update_position_flag(lower, 0x14, 0x11, &point);
        break;
    }

    case 5:
        camera_set_enabled(1);
        actor_note_selected_change(1, self);
        self->rotation_x = 0;
        self->rotation_z = 0;
        self->action = 1;
        self->state = 0;
        break;
    }
}
