typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct PlayerCarriedRunStepResource {
    u8 pad_000[4];
    u32 field_004;
} PlayerCarriedRunStepResource;

typedef struct PlayerCarriedRunStepGlobal {
    u8 pad_000[0x84];
    u32 field_084;
} PlayerCarriedRunStepGlobal;

typedef struct PlayerCarriedRunStepGate {
    s32 first;
    s32 second;
    s32 third;
} PlayerCarriedRunStepGate;

typedef struct PlayerCarriedRunStepObject {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0xA4];
    PlayerCarriedRunStepResource *resource_0E8;
    u8 pad_0EC[0x18];
    u8 field_104[0x24];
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
} PlayerCarriedRunStepObject;

extern PlayerCarriedRunStepGlobal event_flag_bits;
extern s32 player_still_frames;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 fade_overlay_shown;
extern const f32 player_run_speed;
extern const f32 player_walk_speed;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D68;
extern const f32 lbl_80349D94;

extern void player_pose_carry_and_snapshot(PlayerCarriedRunStepObject *object);
extern void player_object_draw_with_follower(PlayerCarriedRunStepObject *object);
extern f32 player_carried_move_by_stick(PlayerCarriedRunStepObject *object);
extern s32 words_blocks_equal(const void *left, const void *right, u32 count);
extern void actor_note_selected_change(s32 event, PlayerCarriedRunStepObject *object);

void player_carried_run_step(PlayerCarriedRunStepObject *object)
{
    PlayerCarriedRunStepGate gate;
    f32 wrapped_position;

    player_pose_carry_and_snapshot(object);
    object->field_190 = object->field_164 / lbl_80349D68;
    object->field_1A8 = lbl_80349D94;
    player_object_draw_with_follower(object);

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1 &&
        (event_flag_bits.field_084 & 0x80000000) == 0) {
        gate.third = 0;
    }
    if (gate.third == 0) {
        if (encounter_gate != -1) {
            gate.second = 0;
        }
    }
    if (gate.second == 0) {
        if (fade_overlay_shown != 1) {
            gate.first = 0;
        }
    }
    if (gate.first == 0) {
        object->field_164 = player_carried_move_by_stick(object);
    }

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1 &&
        (event_flag_bits.field_084 & 0x80000000) == 0) {
        gate.third = 0;
    }
    if (gate.third == 0) {
        if (encounter_gate != -1) {
            gate.second = 0;
        }
    }
    if (gate.second == 0) {
        if (fade_overlay_shown != 1) {
            gate.first = 0;
        }
    }
    if (gate.first != 0) {
        return;
    }

    if (words_blocks_equal(&object->field_038, &object->field_104, 0x24) == 1) {
        if (lbl_80349D44 == object->field_164) {
            player_still_frames++;
            if (player_still_frames < 5) {
                return;
            }
            object->field_170 = 0x16;
            object->field_172 = 0x10;
            actor_note_selected_change(1, object);
            player_still_frames = 0;
            return;
        }
    }

    if (object->field_164 <= player_walk_speed) {
        object->field_170 = 0x17;
        object->field_172 = 0;
        actor_note_selected_change(2, object);
        wrapped_position = object->field_1A0 + object->field_190;
        object->field_18C = wrapped_position;
        if (wrapped_position >= (f32)object->resource_0E8->field_004) {
            object->field_18C -= (f32)object->resource_0E8->field_004;
        }
    } else if (object->field_164 > player_run_speed) {
        object->field_170 = 0x19;
        object->field_172 = 0;
        actor_note_selected_change(3, object);
        wrapped_position = object->field_1A0 + object->field_190;
        object->field_18C = wrapped_position;
        if (wrapped_position >= (f32)object->resource_0E8->field_004) {
            object->field_18C -= (f32)object->resource_0E8->field_004;
        }
    }
}
