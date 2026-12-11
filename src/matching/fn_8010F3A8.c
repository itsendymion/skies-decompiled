typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct PlayerCarriedStandStepGate {
    s32 first;
    s32 second;
    s32 third;
} PlayerCarriedStandStepGate;

typedef struct PlayerCarriedStandStepState {
    u8 pad_000[0x44];
    s32 rotation_044[3];
    u8 pad_050[0x70];
    s32 rotation_source_0C0[3];
    Vec3 direction_0CC;
    Vec3 source_0D8;
    u8 pad_0E4[0x8C];
    u16 field_170;
    u16 state_172;
    u8 pad_174[0x18];
    f32 field_18C;
} PlayerCarriedStandStepState;

extern const f32 lbl_80349D44;
extern const f32 lbl_80349D70;
extern const f32 lbl_80349D7C;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 fade_overlay_shown;
extern u8 event_flag_bits[];

extern void rotation_turn_fixed_pair_reversed(Vec3 *destination_a, Vec3 *destination_b,
                        Vec3 *rotation);
extern void field_ship_ground_feet(PlayerCarriedStandStepState *state);
extern s32 actor_surface_move(u8 *object, s32 angle_offset, f32 scale);
extern void rotation_against_direction_with_roll(s32 rotation[3], const Vec3 *direction,
                        const Vec3 *source);
extern void player_object_draw_with_follower(PlayerCarriedStandStepState *state);
extern f32 controller_stick_magnitude(s32 index, s32 threshold);
extern void actor_note_selected_change(s32 event, PlayerCarriedStandStepState *state);

void player_carried_stand_step(PlayerCarriedStandStepState *state)
{
    PlayerCarriedStandStepGate gate;

    switch (state->state_172) {
    case 0:
        state->rotation_source_0C0[0] = state->rotation_044[0];
        state->rotation_source_0C0[1] = state->rotation_044[1];
        state->rotation_source_0C0[2] = state->rotation_044[2];
        rotation_turn_fixed_pair_reversed(&state->direction_0CC, &state->source_0D8,
                    (Vec3 *)state->rotation_source_0C0);
        field_ship_ground_feet(state);
        state->state_172 = 0x10;
    case 0x10:
        actor_surface_move((u8 *)state, 0, lbl_80349D44);
        rotation_against_direction_with_roll(state->rotation_044, &state->direction_0CC,
                    &state->source_0D8);
        player_object_draw_with_follower(state);

        gate.first = 1;
        gate.second = gate.first;
        gate.third = gate.first;
        if (player_input_diverted != 1) {
            if ((*(u32 *)(event_flag_bits + 0x84) & 0x80000000U) == 0) {
                gate.third = 0;
            }
        }
        if (gate.third == 0 && encounter_gate != -1) {
            gate.second = 0;
        }
        if (gate.second == 0 && fade_overlay_shown != 1) {
            gate.first = 0;
        }
        if (gate.first == 0 && controller_stick_magnitude(0, 0) >= lbl_80349D70) {
            state->field_170 = 0x17;
            state->state_172 = 0;
            actor_note_selected_change(2, state);
            state->field_18C = lbl_80349D7C;
        }
        break;
    }
}
