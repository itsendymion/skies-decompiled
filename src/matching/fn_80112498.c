typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct PlayerShipTurnOntoDockVector {
    f32 x;
    f32 y;
    f32 z;
} PlayerShipTurnOntoDockVector;

typedef struct PlayerShipTurnOntoDockClock {
    s32 frame_00;
    u8 pad_04[0x20];
    s32 value_24;
} PlayerShipTurnOntoDockClock;

typedef struct PlayerShipTurnOntoDockClockHolder {
    u8 pad_00[0x10];
    PlayerShipTurnOntoDockClock *clock_10;
} PlayerShipTurnOntoDockClockHolder;

typedef struct PlayerShipTurnOntoDockOwner {
    u8 pad_000[0x1C8];
    PlayerShipTurnOntoDockClockHolder *holder_1C8;
} PlayerShipTurnOntoDockOwner;

typedef struct PlayerShipTurnOntoDockHeading {
    u8 pad_00[4];
    s32 angle_04;
} PlayerShipTurnOntoDockHeading;

typedef struct PlayerShipTurnOntoDockTable {
    u8 pad_00[4];
    PlayerShipTurnOntoDockOwner *owner_04;
    u8 pad_08[0xA];
    u16 index_12;
    u8 pad_14[0xC];
    PlayerShipTurnOntoDockHeading *heading_20;
} PlayerShipTurnOntoDockTable;

typedef struct PlayerShipTurnOntoDockList {
    s32 count_00;
    void *animations_04[1];
} PlayerShipTurnOntoDockList;

typedef struct PlayerShipTurnOntoDockContext {
    u8 pad_00[0x1C];
    PlayerShipTurnOntoDockList *list_1C;
} PlayerShipTurnOntoDockContext;

typedef struct PlayerShipTurnOntoDockState {
    u8 pad_000[0x38];
    PlayerShipTurnOntoDockVector position_38;
    s32 rotation_44;
    s32 rotation_48;
    s32 rotation_4C;
    u8 pad_050[0x64];
    PlayerShipTurnOntoDockVector offset_B4;
    s32 turn_C0;
    s32 turn_C4;
    s32 turn_C8;
    u8 pad_0CC[0x1C];
    void *animation_E8;
    u8 pad_EC[0x18];
    PlayerShipTurnOntoDockVector position_104;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    u8 pad_11C[0x50];
    s16 flag_16C;
    u8 pad_16E[2];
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
    u8 pad_1BC[0xC];
    PlayerShipTurnOntoDockContext *context_1C8;
    u8 pad_1CC[0x20];
    u8 flag_1EC;
    u8 pad_1ED[0x1F];
    s32 direction_20C;
    u8 pad_210[0x2C];
    void *handle_23C;
} PlayerShipTurnOntoDockState;

typedef struct PlayerShipTurnOntoDockOutput {
    PlayerShipTurnOntoDockVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} PlayerShipTurnOntoDockOutput;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern s32 player_climbing_flag;
extern PlayerShipTurnOntoDockTable *climb_end_volume;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(PlayerShipTurnOntoDockState *state);
extern void follower_sample_offset(PlayerShipTurnOntoDockOutput *output, PlayerShipTurnOntoDockState *state, void *animation, f32 frame);
extern void player_object_draw(PlayerShipTurnOntoDockState *state);
extern void actor_note_selected_change(s32 event, PlayerShipTurnOntoDockState *state);
extern s32 ground_floor_named_mesh(PlayerShipTurnOntoDockVector *position, void *resource, s32 limit, u16 value);
extern void sound_request_stop_by_id(void *handle);
extern s32 angle_difference_wrapped(u16 target, u16 current);
extern s32 ship_motion_ground_test(PlayerShipTurnOntoDockState *state, void *animation);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, PlayerShipTurnOntoDockVector *source, PlayerShipTurnOntoDockVector *destination);
extern void player_motion_offsets_clear(PlayerShipTurnOntoDockState *state);
extern void camera_set_enabled(s32 enabled);

void player_ship_turn_onto_dock(PlayerShipTurnOntoDockState *state) {
    PlayerShipTurnOntoDockOutput output;
    u8 saved[0x24];
    u8 matrix[0x40];
    PlayerShipTurnOntoDockVector origin;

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
        if ((s32)state->flag_1EC == 1) {
            sound_request_stop_by_id(state->handle_23C);
            state->flag_1EC = 0;
        }
        if (angle_difference_wrapped(climb_end_volume->heading_20->angle_04 + 0x4000, state->rotation_48) < 0) {
            state->direction_20C = 1;
        } else {
            state->direction_20C = -1;
        }
        state->state_172 = 2;
    case 2: {
        s32 offset;
        s32 index;
        s32 target;

        index = climb_end_volume->index_12;
        target = state->rotation_48 + state->direction_20C * 0x5B0;
        offset = index * 4;

        while (state->rotation_48 != target) {
            s32 *list = (s32 *)state->context_1C8->list_1C;
            void *animation;

            if (list[0] > index) {
                list = (s32 *)((u8 *)list + offset);
                animation = (void *)list[1];
            } else {
                animation = 0;
            }
            if (ship_motion_ground_test(state, animation) == 1) {
                state->state_172 = 5;
                break;
            }
            state->rotation_48 += state->direction_20C * 0xB6;
        }
        state->field_114 = state->rotation_48;
        break;
    }
    case 5:
        actor_note_selected_change(climb_end_volume->index_12, state);
        state->field_19C = 1;
        if (state->flag_16C == 1) {
            state->position_38.y -= lbl_80349D40;
            render_matrix_set_identity(matrix);
            render_matrix_translate(matrix, state->position_38.x, state->position_38.y, state->position_38.z);
            render_matrix_rotate_zyx(matrix, state->rotation_44, state->rotation_48, state->rotation_4C);
            render_matrix_translate(matrix, state->offset_B4.x, state->offset_B4.y, state->offset_B4.z);
            render_matrix_rotate_zyx(matrix, state->turn_C0, state->turn_C4, state->turn_C8);
            origin.x = lbl_80349D44;
            origin.y = lbl_80349D44;
            origin.z = lbl_80349D44;
            render_matrix_transform_point(matrix, &origin, &state->position_38);
            state->flag_16C = 0;
        }
        state->position_104.x = state->position_38.x;
        state->position_104.y = state->position_38.y;
        state->position_104.z = state->position_38.z;
        state->field_110 = state->rotation_44;
        state->field_114 = state->rotation_48;
        state->field_118 = state->rotation_4C;
        state->state_172 = 0x10;
        break;
    case 0x10:
        if (state->field_198 != 1) {
            break;
        }
        actor_note_selected_change(1, state);
        state->field_19C = 1;
        state->position_104.x = state->position_38.x;
        state->position_104.y = state->position_38.y;
        state->position_104.z = state->position_38.z;
        state->field_110 = state->rotation_44;
        state->field_114 = state->rotation_48;
        state->field_118 = state->rotation_4C;
        state->rotation_44 = 0;
        state->rotation_4C = 0;
        state->state_172 = 0x20;
    case 0x20: {
        s32 value;

        if (climb_end_volume->owner_04->holder_1C8->clock_10->frame_00 > 8) {
            value = climb_end_volume->owner_04->holder_1C8->clock_10->value_24;
        } else {
            value = 0;
        }
        if (ground_floor_named_mesh(&state->position_38, state->resource_1B8, 0xFFFF, value) == 1) {
            player_motion_offsets_clear(state);
            state->state_170 = 1;
            state->state_172 = 0;
        }
        camera_set_enabled(1);
        break;
    }
    }
}
