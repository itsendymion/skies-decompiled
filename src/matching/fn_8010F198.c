typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct PlayerCarriedFastStepLimit {
    u8 pad_00[0x04];
    u32 value_04;
} PlayerCarriedFastStepLimit;

typedef struct PlayerCarriedFastStepGate {
    s32 first;
    s32 second;
    s32 third;
} PlayerCarriedFastStepGate;

typedef struct PlayerCarriedFastStepState {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u8 pad_044[0xA4];
    PlayerCarriedFastStepLimit *limit_E8;
    u8 pad_0EC[0x18];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0x54];
    f32 field_164;
    u8 pad_168[0x08];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x18];
    f32 field_18C;
    f32 field_190;
    u8 pad_194[0x0C];
    f32 field_1A0;
    u8 pad_1A4[0x04];
    f32 field_1A8;
} PlayerCarriedFastStepState;

typedef struct PlayerCarriedFastStepFlags {
    u8 pad_00[0x84];
    u32 flags_84;
} PlayerCarriedFastStepFlags;

extern PlayerCarriedFastStepFlags event_flag_bits;
extern s32 player_still_frames;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 fade_overlay_shown;
extern f32 player_walk_speed;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D94;
extern const f32 lbl_80349DA0;

extern void player_pose_carry_and_snapshot(PlayerCarriedFastStepState *state);
extern f32 player_carried_move_by_stick(PlayerCarriedFastStepState *state);
extern void player_object_draw_with_follower(PlayerCarriedFastStepState *state);
extern s32 words_blocks_equal(const void *first, const void *second, u32 size);
extern void actor_note_selected_change(s32 event, PlayerCarriedFastStepState *state);

void player_carried_fast_step(PlayerCarriedFastStepState *state) {
    PlayerCarriedFastStepGate gate;
    f32 wrapped_position;

    player_pose_carry_and_snapshot(state);
    state->field_190 = state->field_164 / lbl_80349DA0;
    state->field_1A8 = lbl_80349D94;
    player_object_draw_with_follower(state);

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1 &&
        (event_flag_bits.flags_84 & 0x80000000U) == 0) {
        gate.third = 0;
    }
    if (gate.third == 0 && encounter_gate != -1) {
        gate.second = 0;
    }
    if (gate.second == 0 && fade_overlay_shown != 1) {
        gate.first = 0;
    }

    if (gate.first == 0) {
        state->field_164 = player_carried_move_by_stick(state);
    }

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1 &&
        (event_flag_bits.flags_84 & 0x80000000U) == 0) {
        gate.third = 0;
    }
    if (gate.third == 0 && encounter_gate != -1) {
        gate.second = 0;
    }
    if (gate.second == 0 && fade_overlay_shown != 1) {
        gate.first = 0;
    }

    if (gate.first == 0) {
        if (words_blocks_equal(&state->field_038, &state->field_104, 0x24) == 1 &&
            lbl_80349D44 == state->field_164) {
            if (++player_still_frames >= 5) {
                state->state_170 = 0x16;
                state->state_172 = 0x10;
                actor_note_selected_change(1, state);
                player_still_frames = 0;
            }
            return;
        }
        if (state->field_164 > player_walk_speed) {
            state->state_170 = 0x18;
            state->state_172 = 0;
            actor_note_selected_change(0x0A, state);
            wrapped_position = state->field_1A0 + state->field_190;
            state->field_18C = wrapped_position;
            if (wrapped_position >= (f32)state->limit_E8->value_04) {
                state->field_18C -= (f32)state->limit_E8->value_04;
            }
        }
    }
}
