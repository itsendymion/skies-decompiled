typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Actor {
    u8 id;
    u8 unknown1[0xEB];
    u32 flagsEC, flagsF0;
} Actor;
typedef struct ActorBody {
    u8 unknown0[0x3C];
    u32 flags3C;
    u8 unknown40[0xC];
    Actor *actor;
} ActorBody;
typedef struct ActorObject {
    u8 unknown0[0x24];
    ActorBody *body;
} ActorObject;
typedef struct Action {
    u8 unknown0[0x10];
    u32 flags;
    u8 unknown14[4];
    s16 start;
    u8 unknown1A[2];
    s16 end;
    u8 unknown1E[4];
    s16 mode;
} Action;
typedef struct Body {
    u8 unknown0[0x20];
    Vec3 position, direction, rotation;
    u8 unknown44[0x24];
    u32 flags68, flags6C;
    s16 timer;
    u8 unknown72[2];
    ActorObject *owner;
    u8 unknown78[0x10];
    float amplitude;
    Vec3 first, second;
    u8 unknownA4[0x30];
    float angle, speed, acceleration;
    u8 unknownE0[0x2E];
    s16 phase, previous, current;
    u8 unknown114[0x64];
    Action *action;
} Body;
typedef struct Task {
    u8 unknown0[0x18];
    u8 flags, state;
    u8 unknown1A[0xA];
    Body *body;
} Task;
typedef struct Globals {
    u8 unknown0[0x1C4];
    int active;
} Globals;
extern ActorObject *battle_debug_root;
extern u32 battle_debug_flags;
extern Globals battle_state;
extern const float lbl_80348748, lbl_8034874C, lbl_80348754;
extern void battle_character_resolve_partner(ActorObject *);
extern void battle_camera_action_setup(Body *);
extern void battle_mld_add_reference(int);
extern void battle_mld_file_id_release(int);
extern void battle_characters_unfade_all(int);
extern void battle_status_window_show_or_hide_gated(u8, int);
extern int game_rand(void);
extern void battle_camera_action_look_at(Body *), battle_camera_action_orbit_resume(Body *), battle_camera_action_track_to_partner(Body *),
    battle_camera_action_glide_to_target(Body *), battle_camera_action_orbit_then_cut(Body *), battle_camera_action_frame_pair_side(Body *), battle_camera_action_swing_around_point(Body *),
    battle_camera_action_swing_to_actor_point(Body *);
extern void battle_camera_install_body(int, Body *);
extern float battle_distance_3d(Vec3 *, Vec3 *);
extern void battle_camera_offset_with_z_and_rotation(Vec3 *, Vec3 *, Vec3 *, float, float, float);
extern float angle_sine_16bit(int);
extern void direction_angles_from_a_to_b(Vec3 *, Vec3 *, Vec3 *);
extern void battle_characters_set_fade_near_eye(u8, int);
extern void battle_camera_release_body(int, Body *);
extern void arena_free_list0_clone(void *);
extern void battle_command_task_abort_check(Action *, u8 *);
/*
 * Per-frame callback of the camera/actor action task ("SYSTEM CAMERA",
 * spawned by battle_command_system_camera_start): runs the command's mode handler, or a built-in
 * orbit for unlisted modes, until its end frame, then restores the mode
 * and finishes.
 */
void battle_command_system_camera_task(Task *task) {
    Body *body = task->body;
    Actor *actor = body->owner->body->actor;
    /* Actor flag forces teardown. */
    if (actor->flagsEC & 0x00400000U)
        task->state = 250;
    else
        battle_character_resolve_partner(body->owner);
    switch (task->state) {
    case 0:
        /* Debug controls cancel the task (state 3). */
        if ((battle_debug_root && (battle_debug_root->body->flags3C & 0x80)) ||
            (battle_debug_flags & 0x40000000U)) {
            task->state = 3;
            return;
        }
        battle_camera_action_setup(body);
        if ((body->action->flags & 0x80000000U) && !battle_debug_root)
            battle_mld_add_reference(1);
        task->state = 1;
        /* fall through */
    case 1:
        battle_characters_unfade_all(0);
        switch (body->action->mode) {
        case 16:
            if (!(body->action->flags & 0x10000000U))
                battle_status_window_show_or_hide_gated(actor->id, 0);
            break;
        }
        if (body->action->mode == 17) {
            task->state = 2;
            body->previous = body->action->mode;
        } else if (actor->flagsF0 & 0x10000000U) {
            task->state = 2;
            switch (body->action->mode) {
            case 0:
                /* Mode 0 becomes mode 14 half the time. */
                if (game_rand() % 2 == 0 && !battle_debug_root)
                    body->action->mode = 14;
                body->previous = 0;
                break;
            default:
                body->previous = body->action->mode;
                break;
            }
        } else
            break;
        body->current = body->action->mode;
        /* fall through */
    case 2:
        if (body->action->start < body->action->end &&
            body->timer >= body->action->end) {
            task->state = 250;
            return;
        }
        if (body->flags68 & 0x20000000U) {
            task->state = 250;
            return;
        }
        switch (body->action->mode) {
        case 7:
        case 8:
        case 9:
        case 18:
            battle_camera_action_look_at(body);
            break;
        case 15:
        case 16:
            battle_camera_action_orbit_resume(body);
            break;
        case 2:
            battle_camera_action_track_to_partner(body);
            break;
        case 1:
            battle_camera_action_glide_to_target(body);
            break;
        case 0:
            battle_camera_action_orbit_then_cut(body);
            break;
        case 14:
            battle_camera_action_frame_pair_side(body);
            break;
        case 10:
        case 11:
            battle_camera_action_swing_around_point(body);
            break;
        case 17:
            battle_camera_action_swing_to_actor_point(body);
            break;
        default:
            actor = body->owner->body->actor;
            battle_character_resolve_partner(body->owner);
            switch (body->phase) {
            case 0:
                if (body->timer < body->action->start)
                    break;
                /* Install this body in the primary slot. */
                battle_camera_install_body(1, body);
                body->phase = 1;
                /* fall through */
            case 1: {
                float distance = battle_distance_3d(&body->first, &body->second);
                battle_camera_offset_with_z_and_rotation(&body->position, &body->first, &body->second, lbl_80348748,
                            body->speed, lbl_8034874C * (body->amplitude - distance));
                body->speed += body->acceleration;
                /* Vertical bob: lbl_80348754 = 182.04445 (degrees to binary angle). */
                body->position.y +=
                    body->amplitude * angle_sine_16bit((int)(lbl_80348754 * body->angle)) +
                    30.0f;
                if (body->position.y < 3.75f)
                    body->position.y = 3.75f;
                direction_angles_from_a_to_b(&body->direction, &body->rotation, &body->position);
                battle_characters_set_fade_near_eye(actor->id, -1);
                break;
            }
            }
            break;
        }
        if (body->position.y < 1.0f)
            body->position.y = 1.0f;
        break;
    case 249:
    case 250:
        /* Teardown: restore the command record's mode. */
        body->action->mode = body->previous;
        battle_camera_release_body(1, body);
        if ((body->action->flags & 0x80000000U) && !battle_debug_root)
            battle_mld_file_id_release(1);
        switch (body->action->mode) {
        case 17:
            if (actor->flagsF0 & 0x02000000U)
                actor->flagsF0 &= ~0x02000000U;
            break;
        }
        if (body->flags6C & 0x80000000U)
            arena_free_list0_clone(body->action);
        task->flags |= 0x40;
        battle_state.active--;
        return;
    case 3:
        task->flags |= 0x40;
        battle_state.active--;
        return;
    }
    if (body->action->start < body->action->end && body->timer >= body->action->end) {
        task->state = 250;
        return;
    }
    if (body->flags68 & 0x20000000U) {
        task->state = 250;
        return;
    }
    switch (task->state) {
    case 0:
    case 1:
        break;
    default:
        body->timer++;
        break;
    }
    /* Advance the command script. */
    battle_command_task_abort_check(body->action, &task->state);
}
