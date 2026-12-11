typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct PlayerBarsHangStepState {
    u8 pad_000[0x170];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x1C];
    f32 field_190;
} PlayerBarsHangStepState;

typedef struct PlayerBarsHangStepGlobal {
    u8 pad_00[0x20];
    s32 field_20;
} PlayerBarsHangStepGlobal;

extern PlayerBarsHangStepGlobal live_camera;
extern const f32 lbl_80349D40;

extern void player_object_draw_with_follower(PlayerBarsHangStepState *state);
extern s32 stick_sector_relative_to_actor(PlayerBarsHangStepState *state, s32 value);
extern void actor_note_selected_change(s32 event, PlayerBarsHangStepState *state);

void player_bars_hang_step(PlayerBarsHangStepState *state) {
    s32 result;
    s32 current;

    state->field_190 = lbl_80349D40;
    player_object_draw_with_follower(state);
    current = state->state_172;
    switch (current) {
    case 0:
        result = stick_sector_relative_to_actor(state, live_camera.field_20);
        if (result == 0) {
            actor_note_selected_change(43, state);
            state->state_170 = 17;
            state->state_172 = 0;
        } else if (result == 2) {
            actor_note_selected_change(42, state);
            state->state_170 = 18;
            state->state_172 = 0;
        }
        break;
    }
}
