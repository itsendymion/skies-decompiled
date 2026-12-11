typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct PlayerGroundStandStepGate {
    s32 first;
    s32 second;
    s32 third;
} PlayerGroundStandStepGate;

typedef struct PlayerGroundStandStepState {
    u8 pad_000[0xC8];
    s32 field_C8;
    u8 pad_CC[0x164 - 0xCC];
    f32 field_164;
    u8 pad_168[4];
    u16 state_16C;
    u16 state_16E;
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x18C - 0x174];
    f32 field_18C;
    f32 field_190;
    u8 pad_194[0x1E0 - 0x194];
    f32 field_1E0;
} PlayerGroundStandStepState;

extern s32 idle_dimmer_frames;
extern s32 player_input_diverted;
extern s32 encounter_gate;
extern s32 fade_overlay_shown;
extern s32 stick_input_locked;
extern u8 event_flag_bits[];
extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const double lbl_80349D50;
extern const f32 lbl_80349D58;
extern const f32 lbl_80349D7C;
extern const f32 lbl_80349D88;

extern void player_pose_carry_and_snapshot(PlayerGroundStandStepState *state);
extern s32 player_variant_index(void);
extern void actor_note_selected_change(s32 event, PlayerGroundStandStepState *state);
extern void player_object_draw_with_follower(PlayerGroundStandStepState *state);
extern void field_player_volume_push(PlayerGroundStandStepState *state);
extern f32 controller_stick_magnitude(s32 arg0, s32 arg1);

void player_ground_stand_step(PlayerGroundStandStepState *state) {
    f32 value;
    PlayerGroundStandStepGate gate;

    player_pose_carry_and_snapshot(state);
    state->field_164 = lbl_80349D44;
    state->field_190 = lbl_80349D40;
    if (idle_dimmer_frames >= 0x384) {
        if (player_variant_index() == 0) {
            actor_note_selected_change(0xB, state);
            state->field_190 = lbl_80349D88;
        } else {
            actor_note_selected_change(1, state);
        }
    } else {
        actor_note_selected_change(1, state);
    }

    if (lbl_80349D44 != state->field_1E0 && state->field_C8 != 0) {
        if (state->field_1E0 < lbl_80349D44) {
            value = (f32)((double)state->field_1E0 + lbl_80349D50);
            state->field_1E0 = value;
            if (value > lbl_80349D44) {
                state->field_1E0 = lbl_80349D44;
            }
        } else {
            value = (f32)((double)state->field_1E0 - lbl_80349D50);
            state->field_1E0 = value;
            if (value < lbl_80349D44) {
                state->field_1E0 = lbl_80349D44;
            }
        }
        value = state->field_1E0;
        state->field_C8 = (s32)(lbl_80349D58 * value);
        state->state_16C = 1;
    } else {
        state->state_16C = 0;
    }

    player_object_draw_with_follower(state);
    field_player_volume_push(state);

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1) {
        if ((*(u32 *)(event_flag_bits + 0x84) & 0x80000000) == 0) {
            gate.third = 0;
        }
    }
    if (gate.third == 0 && encounter_gate != -1) {
        gate.second = 0;
    }
    if (gate.second == 0 && fade_overlay_shown != 1) {
        gate.first = 0;
    }
    if (gate.first == 0) {
        if (controller_stick_magnitude(0, 0xA) != lbl_80349D44 && stick_input_locked == 0) {
            state->state_170 = 2;
            state->state_172 = 0;
            actor_note_selected_change(2, state);
            state->field_18C = lbl_80349D7C;
        }
    }
}
