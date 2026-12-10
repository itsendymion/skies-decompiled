typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Fn80111DE8Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80111DE8Vector;

typedef struct Fn80111DE8Asset {
    s32 type_00;
    u8 pad_004[0xAC - 0x04];
    void *resource_AC;
} Fn80111DE8Asset;

typedef struct Fn80111DE8Container {
    u8 pad_00[0x1C];
    Fn80111DE8Asset *asset_1C;
} Fn80111DE8Container;

typedef struct Fn80111DE8State {
    u8 pad_000[0x38];
    Fn80111DE8Vector position_38;
    s32 rotation_44;
    s32 rotation_48;
    s32 rotation_4C;
    u8 pad_050[0x98];
    void *animation_E8;
    u8 pad_EC[0x18];
    Fn80111DE8Vector position_104;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    u8 pad_11C[0x54];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x18];
    f32 frame_18C;
    f32 field_190;
    u8 pad_194[4];
    s32 field_198;
    s32 field_19C;
    u8 pad_1A0[0x28];
    Fn80111DE8Container *container_1C8;
} Fn80111DE8State;

typedef struct Fn80111DE8Output {
    Fn80111DE8Vector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} Fn80111DE8Output;

typedef struct Fn80111DE8Global {
    u8 pad_00[0x20];
    s32 field_20;
} Fn80111DE8Global;

extern const f32 lbl_80349D40;
extern s32 player_climbing_flag;
extern Fn80111DE8Global live_camera;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(Fn80111DE8State *state);
extern void follower_sample_offset(Fn80111DE8Output *output,
                        Fn80111DE8State *state,
                        void *animation,
                        f32 frame);
extern void player_object_draw(Fn80111DE8State *state);
extern s32 stick_sector_relative_to_actor(Fn80111DE8State *state, s32 value);
extern void actor_note_selected_change(s32 event, Fn80111DE8State *state);

void player_ship_turn_in_place(Fn80111DE8State *state) {
    Fn80111DE8Output output;
    u8 saved[0x24];
    s32 result;
    s32 current;

    state->field_190 = lbl_80349D40;
    words_copy_block(saved, &state->position_38, 0x24);
    words_copy_block(&state->position_38, &state->position_104, 0x24);
    follower_place_beside_ship(state);
    follower_sample_offset(&output, state, state->animation_E8, state->frame_18C);
    player_object_draw(state);
    player_climbing_flag = 1;
    words_copy_block(&state->position_38, saved, 0x24);

    state->position_38.x = state->position_104.x + output.position.x;
    state->position_38.y = state->position_104.y + output.position.y;
    state->position_38.z = state->position_104.z + output.position.z;
    state->rotation_44 = state->field_110 + output.rotation[0];
    state->rotation_48 = state->field_114 + output.rotation[1];
    state->rotation_4C = state->field_118 + output.rotation[2];

    current = state->state_172;
    switch (current) {
    case 0:
        if (state->field_198 != 1) {
            if (state->animation_E8 !=
                ((state->container_1C8->asset_1C->type_00 > 42)
                     ? state->container_1C8->asset_1C->resource_AC
                     : 0)) {
                break;
            }
        }

        state->position_104.x = state->position_38.x;
        state->position_104.y = state->position_38.y;
        state->position_104.z = state->position_38.z;
        state->field_110 = state->rotation_44;
        state->field_114 = state->rotation_48;
        state->field_118 = state->rotation_4C;
        result = stick_sector_relative_to_actor(state, live_camera.field_20);
        if (result == 0) {
            actor_note_selected_change(0x2B, state);
            state->state_170 = 0x11;
            state->state_172 = 0;
        } else if (result == 2) {
            actor_note_selected_change(0x2C, state);
            state->state_170 = 0x12;
            state->state_172 = 0;
        } else {
            actor_note_selected_change(0x2A, state);
            state->field_19C = 1;
        }
        break;
    }
}
