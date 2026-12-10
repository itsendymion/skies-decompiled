typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct ActorResource {
    u8 pad_000[4];
    u32 field_004;
} ActorResource;

typedef struct ActorGlobal {
    u8 pad_000[0x84];
    u32 field_084;
} ActorGlobal;

typedef struct ActorGate {
    s32 blocked;
    s32 mode_or_override;
    s32 mode;
} ActorGate;

typedef struct ActorObject {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0x84];
    s32 field_0C8;
    u8 pad_0CC[0x1C];
    ActorResource *resource_0E8;
    u8 pad_0EC[0x18];
    Vec field_104;
    u8 field_110[0x18];
    u8 pad_128[0x3C];
    f32 field_164;
    u8 pad_168[4];
    s16 field_16C;
    u8 pad_16E[2];
    s16 field_170;
    s16 field_172;
    u8 pad_174[0x18];
    f32 field_18C;
    f32 field_190;
    u8 pad_194[0x0C];
    f32 field_1A0;
    u8 pad_1A4[4];
    f32 field_1A8;
    u8 pad_1AC[0x34];
    f32 field_1E0;
} ActorObject;

extern ActorGlobal event_flag_bits;
extern s32 player_still_frames;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 fade_overlay_shown;
extern const f32 player_run_speed;
extern const double lbl_80349D50;
extern f32 player_walk_speed;

extern void player_pose_carry_and_snapshot(ActorObject *object);
extern void player_object_draw_with_follower(ActorObject *object);
extern s32 words_blocks_equal(const void *left, const void *right, u32 count);
extern void actor_note_selected_change(s32 event, ActorObject *object);

extern f32 player_walk_motion_rate;
extern f32 player_stick_move_pitched(ActorObject *object, Vec *previous);
extern void field_player_volume_push(ActorObject *object);

void player_ground_move_ramped_step(ActorObject *object)
{
    ActorGate gate;
    f32 wrapped_position, input, rate;
    Vec previous;

    previous.x = object->field_104.x;
    previous.y = object->field_104.y;
    previous.z = object->field_104.z;

    player_pose_carry_and_snapshot(object);
    rate = object->field_164 / 0.7f;
    object->field_190 = rate * player_walk_motion_rate;
    object->field_1A8 = (1.0f / 3.0f) / player_walk_motion_rate;
    input = object->field_1E0;
    if (0.0f != input && object->field_0C8 != 0) {
        if (input < 0.0f) {
            input = input + lbl_80349D50;
            object->field_1E0 = input;
            if (input > 0.0f) {
                object->field_1E0 = 0.0f;
            }
        } else {
            input = input - lbl_80349D50;
            object->field_1E0 = input;
            if (input < 0.0f) {
                object->field_1E0 = 0.0f;
            }
        }
        object->field_0C8 = (65536.0f / 360.0f) * object->field_1E0;
        object->field_16C = 1;
    } else {
        object->field_16C = 0;
    }
    player_object_draw_with_follower(object);

    gate.blocked = 1;
    gate.mode_or_override = gate.blocked;
    gate.mode = gate.blocked;
    if (player_input_diverted != 1 &&
        (event_flag_bits.field_084 & 0x80000000) == 0) {
        gate.mode = 0;
    }
    if (gate.mode == 0) {
        if (encounter_gate != -1) {
            gate.mode_or_override = 0;
        }
    }
    if (gate.mode_or_override == 0) {
        if (fade_overlay_shown != 1) {
            gate.blocked = 0;
        }
    }
    if (gate.blocked == 0) {
        object->field_164 = player_stick_move_pitched(object, &previous);
    }

    field_player_volume_push(object);

    gate.blocked = 1;
    gate.mode_or_override = gate.blocked;
    gate.mode = gate.blocked;
    if (player_input_diverted != 1 &&
        (event_flag_bits.field_084 & 0x80000000) == 0) {
        gate.mode = 0;
    }
    if (gate.mode == 0) {
        if (encounter_gate != -1) {
            gate.mode_or_override = 0;
        }
    }
    if (gate.mode_or_override == 0) {
        if (fade_overlay_shown != 1) {
            gate.blocked = 0;
        }
    }
    if (gate.blocked != 0) {
        return;
    }

    if (words_blocks_equal(&object->field_038, &object->field_104, 0x24) == 1) {
        if (0.0f == object->field_164) {
            player_still_frames++;
            if (player_still_frames < 5) {
                return;
            }
            object->field_170 = 1;
            object->field_172 = 0;
            actor_note_selected_change(1, object);
            player_still_frames = 0;
            return;
        }
    }

    if (object->field_164 <= player_walk_speed) {
        object->field_170 = 2;
        object->field_172 = 0;
        actor_note_selected_change(2, object);
        wrapped_position = object->field_1A0 + object->field_190;
        object->field_18C = wrapped_position;
        if (wrapped_position >= (f32)object->resource_0E8->field_004) {
            object->field_18C -= (f32)object->resource_0E8->field_004;
        }
    } else if (object->field_164 > player_run_speed) {
        object->field_170 = 4;
        object->field_172 = 0;
        actor_note_selected_change(3, object);
        wrapped_position = object->field_1A0 + object->field_190;
        object->field_18C = wrapped_position;
        if (wrapped_position >= (f32)object->resource_0E8->field_004) {
            object->field_18C -= (f32)object->resource_0E8->field_004;
        }
    }
}
