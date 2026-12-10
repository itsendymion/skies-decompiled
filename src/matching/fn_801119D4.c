typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Fn801119D4State {
    u8 pad_000[0x170];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x1C];
    f32 field_190;
} Fn801119D4State;

typedef struct Fn801119D4Global {
    u8 pad_00[0x20];
    s32 field_20;
} Fn801119D4Global;

extern Fn801119D4Global live_camera;
extern const f32 lbl_80349D40;

extern void player_object_draw_with_follower(Fn801119D4State *state);
extern s32 stick_sector_relative_to_actor(Fn801119D4State *state, s32 value);
extern void actor_note_selected_change(s32 event, Fn801119D4State *state);

void player_bars_hang_step(Fn801119D4State *state) {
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
