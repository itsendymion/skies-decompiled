typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct PlayerShipDockMotionVector {
    f32 x;
    f32 y;
    f32 z;
} PlayerShipDockMotionVector;

typedef struct PlayerShipDockMotionCount {
    u8 pad_00[0x10];
    struct PlayerShipDockMotionValue *value_10;
} PlayerShipDockMotionCount;

typedef struct PlayerShipDockMotionValue {
    s32 type_00;
    u8 pad_004[0x20];
    s32 count_24;
} PlayerShipDockMotionValue;

typedef struct PlayerShipDockMotionBridge {
    u8 pad_000[0x1C8];
    PlayerShipDockMotionCount *count_1C8;
} PlayerShipDockMotionBridge;

typedef struct PlayerShipDockMotionLink {
    u8 pad_00[4];
    PlayerShipDockMotionBridge *bridge_04;
} PlayerShipDockMotionLink;

typedef struct PlayerShipDockMotionContainer {
    u8 pad_00[0x10];
    PlayerShipDockMotionLink *link_10;
} PlayerShipDockMotionContainer;

typedef struct PlayerShipDockMotionState {
    u8 pad_000[0x38];
    PlayerShipDockMotionVector position_38;
    s32 rotation_44;
    s32 rotation_48;
    s32 rotation_4C;
    u8 pad_050[0x98];
    void *animation_E8;
    u8 pad_EC[0x18];
    PlayerShipDockMotionVector position_104;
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
    u8 pad_1A0[0x18];
    void *resource_1B8;
    u8 pad_1BC[8];
    PlayerShipDockMotionContainer *container_1C4;
} PlayerShipDockMotionState;

typedef struct PlayerShipDockMotionOutput {
    PlayerShipDockMotionVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} PlayerShipDockMotionOutput;

typedef struct PlayerShipDockMotionGlobal {
    u8 pad_00[0x20];
    s32 field_20;
} PlayerShipDockMotionGlobal;

extern const f32 lbl_80349D40;
extern s32 player_climbing_flag;
extern PlayerShipDockMotionGlobal live_camera;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(PlayerShipDockMotionState *state);
extern void follower_sample_offset(PlayerShipDockMotionOutput *output,
                        PlayerShipDockMotionState *state,
                        void *animation,
                        f32 frame);
extern void player_object_draw(PlayerShipDockMotionState *state);
extern void actor_note_selected_change(s32 event, PlayerShipDockMotionState *state);
extern s32 ground_floor_named_mesh(PlayerShipDockMotionVector *position,
                       void *resource,
                       s32 limit,
                       u16 value);

void player_ship_dock_motion(PlayerShipDockMotionState *state) {
    PlayerShipDockMotionOutput output;
    u8 saved[0x24];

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

    switch (state->state_172) {
    case 0:
        if (state->field_198 == 1) {
            state->position_104.x = state->position_38.x;
            state->position_104.y = state->position_38.y;
            state->position_104.z = state->position_38.z;
            state->field_110 = state->rotation_44;
            state->field_114 = state->rotation_48;
            state->field_118 = state->rotation_4C;
            actor_note_selected_change(0x29, state);
            state->field_19C = 1;
            state->state_172 = 0x10;
        }
        break;

    case 0x10:
        if (state->field_198 == 1) {
            state->position_104.x = state->position_38.x;
            state->position_104.y = state->position_38.y;
            state->position_104.z = state->position_38.z;
            state->field_110 = state->rotation_44;
            state->field_114 = state->rotation_48;
            state->field_118 = state->rotation_4C;
            actor_note_selected_change(1, state);
            state->field_19C = 1;
            if (ground_floor_named_mesh(
                    &state->position_38,
                    state->resource_1B8,
                    0xFFFF,
                    (u16)((state->container_1C4->link_10->bridge_04->count_1C8->value_10->type_00 > 8)
                              ? state->container_1C4->link_10->bridge_04->count_1C8->value_10->count_24
                              : 0)) == 1) {
                state->state_170 = 1;
                state->state_172 = 0;
            }
        }
        break;
    }
}
