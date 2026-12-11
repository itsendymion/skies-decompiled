typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    s8 id;
    u8 unknown1[3];
    /* Calls consume both the signed selector and its raw byte value. */
    union {
        s8 kind;
        u8 raw;
    } other;
    u8 unknown5;
    s16 type;
    u8 unknown8[0x290];
    u32 value298;
} Actor;
typedef struct {
    u8 unknown0[0x10];
    void *link;
    u8 unknown14[0x38];
    Actor *actor;
} Inner;
typedef struct {
    u8 unknown0[0x24];
    Inner *inner;
} Object;
typedef struct {
    u8 unknown0[0x10];
    u32 flags;
    u8 unknown14[4];
    s16 start;
    u8 unknown1a[4];
    s16 wait;
    s16 duration;
    u8 unknown22[2];
} Action;
typedef struct Body {
    u8 unknown0[0x20];
    Vec3 position, direction, rotation;
    u8 unknown44[0x2C];
    s16 timer;
    u8 unknown72[2];
    Object *owner;
    u8 unknown78[0x2C];
    Vec3 position_step, rotation_step;
    u8 unknownbc[0x38];
    Vec3 target_position, target_rotation;
    s16 countdown, phase;
    u8 unknown110[0x68];
    Action *action;
} Body;
typedef struct {
    u8 unknown0[0x88];
    Body body;
} Globals;
extern Globals battle_camera_globals;
extern const float lbl_80348748;
extern void battle_character_resolve_partner(Object *);
extern int battle_match_list_predicate(void *, int, int, int, int, int, u32);
extern s16 battle_selection_pair_resolved(s16 *, s16 *);
extern void battle_camera_install_body(int, Body *), battle_camera_choose_orbit_speed(Body *);
extern void battle_vector_copy(Vec3 *, Vec3 *), battle_vector_add(Vec3 *, Vec3 *),
    battle_vector_copy_words(Vec3 *, Vec3 *);
extern void battle_character_scaled_position(Vec3 *, int, float, float), battle_character_last_node_position(Object *, Vec3 *);
extern void battle_vector_subtract(Vec3 *, Vec3 *, Vec3 *), direction_angles_from_a_to_b(Vec3 *, Vec3 *, Vec3 *);
extern void battle_characters_set_fade_near_eye(s8, int), battle_character_unfade(int, int), battle_status_window_show_or_hide_gated(s8, int),
    battle_status_window_set_step_gated(s8, int);
static inline int special_type(s16 type) {
    switch (type) {
    case 4:
    case 5:
    case 9:
    case 10:
        return 1;
    default:
        return 0;
    }
}
void battle_camera_action_glide_to_target(Body *body) {
    Object *object = body->owner;
    Actor *actor = object->inner->actor;
    int special = 0;
    s16 first, second;
    Body saved;
    battle_character_resolve_partner(object);
    if (actor->type == 4 && battle_match_list_predicate(*(void **)((u8 *)object->inner->link + 0x30), 4,
                                        0, 42, 3, 2, actor->value298))
        special = 1;
    switch (body->phase) {
    case 0:
        if (body->timer < body->action->start)
            break;
        if (battle_selection_pair_resolved(&first, &second) && !special) {
            saved = battle_camera_globals.body;
            battle_camera_install_body(1, body);
            battle_camera_globals.body = saved;
        } else
            battle_camera_install_body(1, body);
        battle_camera_choose_orbit_speed(body);
        battle_vector_copy(&body->rotation, &body->target_rotation);
        object = body->owner;
        battle_character_scaled_position(&body->position, object->inner->actor->id, lbl_80348748,
                    lbl_80348748);
        battle_character_last_node_position(object, &body->rotation);
        if (body->action->duration) {
            battle_vector_subtract(&body->position, &body->target_position, &body->position_step);
            body->position_step.x /= body->action->duration;
            body->position_step.y /= body->action->duration;
            body->position_step.z /= body->action->duration;
            battle_vector_subtract(&body->rotation, &body->target_rotation, &body->rotation_step);
            body->rotation_step.x /= body->action->duration;
            body->rotation_step.y /= body->action->duration;
            body->rotation_step.z /= body->action->duration;
        } else {
            battle_vector_copy(&body->target_position, &body->position);
            battle_vector_copy(&body->target_rotation, &body->rotation);
        }
        direction_angles_from_a_to_b(&body->direction, &body->rotation, &body->position);
        body->countdown = body->action->wait;
        battle_characters_set_fade_near_eye(actor->id, -1);
        body->phase = 1;
    case 1:
        if (body->countdown) {
            body->countdown--;
            battle_characters_set_fade_near_eye(actor->id, -1);
            battle_character_unfade(actor->id, 0);
            battle_status_window_show_or_hide_gated(actor->id, 0);
        } else {
            body->countdown = body->action->duration;
            battle_characters_set_fade_near_eye(actor->id, actor->other.raw);
            battle_character_unfade(actor->id, 0);
            battle_character_unfade(actor->other.kind, 0);
            body->phase = 2;
            if (special_type(actor->type))
                battle_status_window_show_or_hide_gated(actor->id, 1);
            battle_status_window_set_step_gated(actor->id, 1);
        }
        break;
    case 2:
        if (body->countdown) {
            battle_characters_set_fade_near_eye(actor->id, actor->other.raw);
            battle_character_unfade(actor->id, 0);
            battle_character_unfade(actor->other.kind, 1);
            battle_vector_add(&body->position_step, &body->position);
            battle_vector_add(&body->rotation_step, &body->rotation);
            direction_angles_from_a_to_b(&body->direction, &body->rotation, &body->position);
            body->countdown--;
        } else {
            battle_characters_set_fade_near_eye(actor->id, actor->other.raw);
            battle_character_unfade(actor->id, 0);
            battle_character_unfade(actor->other.kind, 1);
            if (!(body->action->flags & 0x10000000) && special_type(actor->type))
                battle_status_window_show_or_hide_gated(actor->other.kind, 1);
        }
        break;
    }
    if (battle_selection_pair_resolved(&first, &second) && !special) {
        battle_vector_copy(&battle_camera_globals.body.position, &body->position);
        battle_vector_copy(&battle_camera_globals.body.rotation, &body->rotation);
        battle_vector_copy_words(&battle_camera_globals.body.direction, &body->direction);
    } else
        battle_camera_globals.body = *body;
}
