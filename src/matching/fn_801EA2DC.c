typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct AngleVec {
    s32 x;
    s32 y;
    s32 z;
} AngleVec;

typedef struct SpawnRecord {
    u8 pad_00[0x24];
    u32 radius_24;
} SpawnRecord;

typedef struct SpawnController {
    u8 pad_00[0x10];
    SpawnRecord *record_10;
} SpawnController;

typedef struct TimerRecord {
    u8 pad_00[4];
    u32 limit_04;
} TimerRecord;

typedef struct Anchor {
    u8 pad_00[0x38];
    Vec3f position_38;
} Anchor;

typedef struct Actor {
    u8 pad_000[0x38];
    Vec3f position_38;
    AngleVec rotation_44;
    f32 scale_50[3];
    u8 pad_05C[0x8C];
    TimerRecord *timer_E8;
    u8 pad_0EC[0x84];
    u16 pose_170;
    u8 pad_172[0x1A];
    f32 elapsed_18C;
    u8 pad_190[0x38];
    SpawnController *controller_1C8;
    u8 pad_1CC[0x20];
    s8 phase_1EC;
    u8 pad_1ED[0x15];
    s16 state_202;
    s16 stage_204;
    s16 ticks_206;
    u8 pad_208[0x2A];
    u16 slot_232;
    u8 pad_234[0x18];
    Vec3f target_24C;
    u8 pad_258[0x2C];
} Actor;

typedef struct ActorTask {
    u8 pad_00[8];
    struct TaskOwner *owner_08;
    u8 pad_0C[0xC];
    u8 flags_18;
    u8 pad_19[0xB];
    Actor *actor_24;
} ActorTask;

typedef struct TaskOwner {
    u8 pad_00[0x18];
    u8 flags_18;
} TaskOwner;

typedef struct Cage {
    Vec3f centre;
    Vec3f extent;
    f32 pad_18[2];
} Cage;

typedef struct StageInfo {
    u32 pad_00[2];
    u32 flags_08;
} StageInfo;


extern Cage camera_view;
extern StageInfo *pad_record_table[6];
typedef struct FieldPuzzleMarkerTaskDescriptor {
    u32 field_00;
    s32 field_04;
    u32 field_08;
} FieldPuzzleMarkerTaskDescriptor;

/* Translation-unit statics at field_puzzle_statics (addressed through the .bss section base). */
static f32 s_tint[3];
static Vec3f s_camera_previous;
static Vec3f s_camera_current;
static Vec3f s_step;
static Vec3f s_facing;
static FieldPuzzleMarkerTaskDescriptor s_descriptors[30];
static Vec3f s_positions[30];
static Vec3f s_slots[30];
extern s32 encounter_gate;
extern Anchor *player_actor;
extern s32 field_puzzle_mode;
extern s16 field_puzzle_a_presses;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_marker_grown;
extern s32 field_puzzle_miss_timer;

extern f32 geometry_points_distance(const Vec3f *from, const Vec3f *to);
extern void angle_pitch_and_yaw_of_vector(AngleVec *angles, const Vec3f *delta);
extern void draw_fixed_colour_line(const Vec3f *facing, Vec3f *position);
extern void route_object_draw_with_textures(Actor *actor);
extern void actor_record_motion_restart(Actor *actor, u32 pose);
extern s32 sound_effect_play(s32 channel, s32 enabled, s32 cue);
extern f64 fn_80262840(f64 value);
extern f64 fn_802622D8(f64 value);

/*
 * Matching-only layout aid: GC/1.3.2 lays out .bss statics in first-use order, so this
 * accessor (dropped by the function selector) references them in retail order.
 */
void *fn_801EA2DC_statics(s32 index)
{
    if (index == 0) {
        return s_tint;
    }
    if (index == 1) {
        return &s_camera_previous;
    }
    if (index == 2) {
        return &s_camera_current;
    }
    if (index == 3) {
        return &s_step;
    }
    if (index == 4) {
        return &s_facing;
    }
    if (index == 5) {
        return s_descriptors;
    }
    if (index == 6) {
        return s_positions;
    }
    return s_slots;
}

void field_puzzle_marker_task(ActorTask *task) {
    Actor *actor;
    AngleVec angles;
    Vec3f anchor;
    Vec3f target;
    f32 distance;
    s32 i;
    s16 ticks;

    if ((task->owner_08->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }

    actor = task->actor_24;
    anchor.x = player_actor->position_38.x;
    anchor.y = player_actor->position_38.y;
    anchor.z = player_actor->position_38.z;
    target.x = actor->target_24C.x;
    target.y = actor->target_24C.y;
    target.z = actor->target_24C.z;
    distance = geometry_points_distance(&anchor, &target);
    angle_pitch_and_yaw_of_vector(&angles, &camera_view.extent);

    switch (actor->state_202) {
    case 0:
        if (field_puzzle_mode == 2) {
            if (field_puzzle_a_presses == 2 && actor->phase_1EC == 0) {
                actor->state_202 = 1;
                sound_effect_play(0, 1, 0x22);
                actor->phase_1EC = 1;
                field_puzzle_alert_state = 9;
            }
        } else if (encounter_gate == 1) {
            if (distance < (f32)actor->controller_1C8->record_10->radius_24 &&
                (pad_record_table[0]->flags_08 & 0x100) != 0 && field_puzzle_miss_timer == 0 &&
                actor->phase_1EC == 0) {
                if (field_puzzle_alert_state != 0) {
                    if (field_puzzle_alert_state == 8) {
                        actor->state_202 = 1;
                        sound_effect_play(0, 1, 0x22);
                        actor->phase_1EC = 1;
                        field_puzzle_alert_state = 9;
                    }
                } else {
                    field_puzzle_miss_timer = 1;
                    sound_effect_play(0, 1, 3);
                }
            }
        }
        if (field_puzzle_miss_timer > 0) {
            if (field_puzzle_miss_timer++ > 0x1E) {
                field_puzzle_miss_timer = 0;
            }
        }
        break;

    case 1:
        angle_pitch_and_yaw_of_vector(&angles, &camera_view.extent);
        s_facing.x =
            3.75f * camera_view.extent.x +
            (fn_80262840(0.00009587378f * (f32)angles.y) *
                 (-1.6f * fn_80262840(0.00009587378f * (f32)angles.x)) +
             camera_view.centre.x);
        s_facing.y =
            3.75f * camera_view.extent.y +
            (-1.6f * fn_802622D8(0.00009587378f * (f32)angles.x) +
             camera_view.centre.y);
        s_facing.z =
            3.75f * camera_view.extent.z +
            (fn_802622D8(0.00009587378f * (f32)angles.y) *
                 (-1.6f * fn_80262840(0.00009587378f * (f32)angles.x)) +
             camera_view.centre.z);

        actor->position_38.x = s_facing.x;
        actor->position_38.y = s_facing.y;
        actor->position_38.z = s_facing.z;
        actor->rotation_44.x = -angles.x;
        actor->rotation_44.y = angles.y - 0x8000;
        actor->rotation_44.z = angles.z;

        s_step.x = (s_slots[actor->slot_232].x - camera_view.centre.x) / 10.0f;
        s_step.y = (2.5f + s_slots[actor->slot_232].y - camera_view.centre.y) / 10.0f;
        s_step.z = (s_slots[actor->slot_232].z - camera_view.centre.z) / 10.0f;

        actor->ticks_206 = 0;
        actor->pose_170 = 0;
        actor->state_202 = 2;
        actor->stage_204 = 0;
        actor->scale_50[0] = 1.0f;
        actor->scale_50[1] = 1.0f;
        actor->scale_50[2] = 1.0f;
        /* fall through */

    case 2:
        actor->position_38.x = actor->position_38.x + s_step.x;
        actor->position_38.y = actor->position_38.y + s_step.y;
        actor->position_38.z = actor->position_38.z + s_step.z;
        draw_fixed_colour_line(&s_facing, &actor->position_38);
        ticks = actor->ticks_206;
        actor->ticks_206 = ticks + 1;
        if (ticks > 9) {
            actor->state_202 = 3;
            actor->ticks_206 = 0;
        }
        actor->elapsed_18C = 0.0f;
        route_object_draw_with_textures(actor);
        break;

    case 3:
        if (actor->stage_204 == 0 && actor != 0 && actor->pose_170 != 0xE &&
            actor != 0) {
            actor->pose_170 = 0xE;
            actor_record_motion_restart(actor, actor->pose_170);
        }
        if (actor->elapsed_18C >=
            (f32)actor->timer_E8->limit_04 - 1.0f) {
            sound_effect_play(0, 1, 0x25);
            actor->elapsed_18C = 0.0f;
        }
        for (i = 0; i < 3; i++) {
            if (actor->stage_204 == 0) {
                actor->scale_50[i] += 0.5f;
                if (actor->scale_50[i] > 3.5f) {
                    actor->scale_50[i] = 3.5f;
                    actor->stage_204 = 1;
                    field_puzzle_marker_grown = 1;
                }
            } else {
                actor->scale_50[i] = actor->scale_50[i] - 0.5f;
                if (actor->scale_50[i] < 1.0f) {
                    actor->scale_50[i] = 1.0f;
                    actor->stage_204 = 2;
                    actor->state_202 = 4;
                }
            }
        }
        draw_fixed_colour_line(&s_facing, &actor->position_38);
        route_object_draw_with_textures(actor);
        break;

    case 4:
        actor->position_38.x =
            actor->position_38.x - 2.0 * s_step.x;
        actor->position_38.y =
            actor->position_38.y - 2.0 * s_step.y;
        actor->position_38.z =
            actor->position_38.z - 2.0 * s_step.z;
        draw_fixed_colour_line(&s_facing, &actor->position_38);
        ticks = actor->ticks_206;
        actor->ticks_206 = ticks + 1;
        if (ticks >= 4) {
            actor->state_202 = 0;
            actor->ticks_206 = 0;
            actor->phase_1EC = 2;
        }
        actor->elapsed_18C = 0.0f;
        route_object_draw_with_textures(actor);
        break;
    }
}
