typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct PlayerClimbMotionStepVector {
    f32 x;
    f32 y;
    f32 z;
} PlayerClimbMotionStepVector;

typedef struct PlayerClimbMotionStepRecord {
    PlayerClimbMotionStepVector position;
    f32 field_0C;
    f32 field_10;
    u32 field_14;
    f32 field_18;
    s32 field_1C;
    s32 field_20;
    f32 field_24;
    u32 field_28;
    s32 field_2C;
} PlayerClimbMotionStepRecord;

typedef struct PlayerClimbMotionStepResource {
    u8 pad_00[0x2A];
    u16 identifier;
} PlayerClimbMotionStepResource;

typedef struct PlayerClimbMotionStepState {
    u8 pad_000[0x38];
    PlayerClimbMotionStepVector position_38;
    s32 rotation_44;
    s32 rotation_48;
    s32 rotation_4C;
    u8 pad_050[0x98];
    void *animation_E8;
    u8 pad_EC[0x18];
    PlayerClimbMotionStepVector position_104;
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
    PlayerClimbMotionStepResource *resource_1B8;
} PlayerClimbMotionStepState;

typedef struct PlayerClimbMotionStepOutput {
    PlayerClimbMotionStepVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} PlayerClimbMotionStepOutput;

typedef struct PlayerClimbMotionStepValue {
    u8 pad_00[4];
    u32 value_04;
} PlayerClimbMotionStepValue;

typedef struct PlayerClimbMotionStepDescriptor {
    u8 pad_00[0x18];
    PlayerClimbMotionStepVector *position_18;
    u8 pad_1C[4];
    PlayerClimbMotionStepValue *field_20;
} PlayerClimbMotionStepDescriptor;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D5C;
extern const f32 lbl_80349D68;
extern s32 player_climbing_flag;
extern PlayerClimbMotionStepDescriptor *player_climb_volume;

extern void camera_set_enabled(s32 enabled);
extern void player_object_draw_with_follower(PlayerClimbMotionStepState *state);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(PlayerClimbMotionStepState *state);
extern void follower_sample_offset(PlayerClimbMotionStepOutput *output,
                        PlayerClimbMotionStepState *state,
                        void *animation,
                        f32 frame);
extern void player_object_draw(PlayerClimbMotionStepState *state);
extern void actor_note_selected_change(s32 event, PlayerClimbMotionStepState *state);
extern void script_object_queue_path_follow(u16 identifier, s32 count,
                        const PlayerClimbMotionStepRecord *record, ...);
extern s32 script_object_queue_tag0a(u16 identifier, const PlayerClimbMotionStepVector *position,
                       u32 field_28, u32 field_2C, u32 field_30,
                       s32 amount);
extern s32 script_task_queue_tag0d(u16 identifier);

void player_climb_motion_step(PlayerClimbMotionStepState *state) {
    PlayerClimbMotionStepVector position;
    PlayerClimbMotionStepOutput output;
    PlayerClimbMotionStepRecord record;
    u8 saved[0x24];
    f32 scale;

    state->field_190 = lbl_80349D40;
    if (state->state_172 == 0 || state->state_172 == 1) {
        player_object_draw_with_follower(state);
    } else {
        words_copy_block(saved, &state->position_38, 0x24);
        words_copy_block(&state->position_38, &state->position_104, 0x24);
        follower_place_beside_ship(state);
        follower_sample_offset(&output, state, state->animation_E8, state->frame_18C);
        player_object_draw(state);
        player_climbing_flag = 1;
        words_copy_block(&state->position_38, saved, 0x24);
    }

    switch (state->state_172) {
    case 0:
        camera_set_enabled(0);
        record.position.x = player_climb_volume->position_18->x;
        record.position.y = state->position_38.y;
        record.position.z = player_climb_volume->position_18->z;
        record.field_18 = lbl_80349D68;
        record.field_1C = 2;
        record.field_20 = 0x7FFFFFFF;
        record.field_24 = lbl_80349D40;
        record.field_28 = state->resource_1B8->identifier;
        record.field_2C = 1;
        script_object_queue_path_follow(0xFFFF, 1, &record);

        scale = lbl_80349D5C;
        position.x = lbl_80349D44;
        position.y = scale * (f32)(s32)(player_climb_volume->field_20->value_04 & 0xFFFF);
        position.z = lbl_80349D44;
        script_object_queue_tag0a(0xFFFF, &position, 0xA, 2, 0x7FFFFFFF, 0xC8);
        script_task_queue_tag0d(0xFFFF);
        state->state_172 = 1;
        break;

    case 1:
        state->position_104.x = state->position_38.x;
        state->position_104.y = state->position_38.y;
        state->position_104.z = state->position_38.z;
        state->field_110 = state->rotation_44;
        state->field_114 = state->rotation_48;
        state->field_118 = state->rotation_4C;
        actor_note_selected_change(0x28, state);
        state->state_172 = 5;
        break;

    case 5:
        if (state->field_19C == 1) {
            state->state_172 = 0x10;
        }
        break;

    case 0x10:
        state->position_38.x = state->position_104.x + output.position.x;
        state->position_38.y = state->position_104.y + output.position.y;
        state->position_38.z = state->position_104.z + output.position.z;
        state->rotation_44 = state->field_110 + output.rotation[0];
        state->rotation_48 = state->field_114 + output.rotation[1];
        state->rotation_4C = state->field_118 + output.rotation[2];
        state->state_170 = 0x10;
        state->state_172 = 0;
        break;
    }
}
