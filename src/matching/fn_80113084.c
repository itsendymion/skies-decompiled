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

typedef struct RouteState {
    u8 pad_000[0x38];
    f32 position_x_038;
    f32 position_y_03C;
    f32 position_z_040;
    s32 rotation_x_044;
    s32 rotation_y_048;
    s32 rotation_z_04C;
    u8 pad_050[0x64];
    Vec3 velocity_0B4;
    s32 rotation_0C0;
    s32 rotation_0C4;
    s32 rotation_0C8;
    u8 pad_0CC[0x1C];
    void *animation_E8;
    u8 pad_EC[0x18];
    Vec3 saved_position_104;
    u8 pad_110[0x5C];
    u16 state_16C;
    u16 state_16E;
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x18];
    f32 frame_step_18C;
    f32 timer_190;
    u8 pad_194[4];
    s32 active_198;
    s32 complete_19C;
    u8 pad_1A0[0x18];
    void *route_1B8;
    u8 pad_1BC[0x30];
    u8 field_1EC;
} RouteState;

typedef struct EffectRecord {
    f32 x;
    f32 z;
    f32 target_x;
    u8 pad_00C[0x0C];
    f32 scale;
    s32 kind;
    s32 mask;
    f32 height;
    u32 id;
    s32 mode;
} EffectRecord;

typedef struct RouteDescriptor {
    u8 pad_00[0x12];
    u16 kind;
    u8 pad_14[4];
    Vec3 *position;
} RouteDescriptor;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D5C;
extern const f32 lbl_80349D68;
extern const f32 lbl_80349D74;
extern const f32 lbl_80349DA8;
extern const f32 lbl_80349DE0;
extern s32 player_climbing_flag;
extern RouteDescriptor *player_climb_volume;
extern EffectRecord climb_mount_path_follow;

extern void player_object_draw_with_follower(RouteState *state);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(RouteState *state);
extern void follower_sample_offset(void *output, RouteState *state, void *animation, f32 frame);
extern void player_object_draw(RouteState *state);
extern void camera_set_enabled(s32 enabled);
extern f32 vector_normalise(Vec3 *vector);
extern f32 geometry_points_distance(const void *first, const void *second);
extern s32 script_object_queue_path_follow(u32 identifier, u32 count, const void *record, ...);
extern s32 camera_yaw_between_points(const Vec3 *first, const Vec3 *second);
extern s32 script_object_queue_tag0a(u32 identifier, const Vec3 *position,
                       u32 first, u32 second, u32 third, s32 amount);
extern s32 script_task_queue_tag0d(s32 identifier);
extern void actor_note_selected_change(s32 event, RouteState *state);

void player_climb_mount_step(RouteState *state) {
    u8 output[0x24];
    u8 effect_position[0x24];
    Vec3 delta;
    Vec3 destination;
    Vec3 spawn_position;
    u8 local[0x24];
    f32 distance;
    f32 limit;
    f32 scale;
    RouteDescriptor *descriptor;

    state->timer_190 = lbl_80349D40;
    if (state->state_172 == 0 || state->state_172 == 1) {
        player_object_draw_with_follower(state);
    } else {
        words_copy_block(local, &state->position_x_038, 0x24);
        words_copy_block(&state->position_x_038, &state->saved_position_104, 0x24);
        follower_place_beside_ship(state);
        follower_sample_offset(output, state, state->animation_E8, state->frame_step_18C);
        player_object_draw(state);
        player_climbing_flag = 1;
        words_copy_block(&state->position_x_038, local, 0x24);
    }

    switch (state->state_172) {
    case 0:
        state->field_1EC = 0;
        camera_set_enabled(0);
        delta.x = state->position_x_038 - player_climb_volume->position->x;
        delta.y = lbl_80349D44;
        delta.z = state->position_z_040 - player_climb_volume->position->z;
        vector_normalise(&delta);
        destination.x = player_climb_volume->position->x;
        destination.y = state->position_y_03C;
        destination.z = player_climb_volume->position->z;
        distance = geometry_points_distance(&state->position_x_038, &destination);
        descriptor = player_climb_volume;
        scale = (descriptor->kind == 0x22) ? lbl_80349D74 : lbl_80349DA8;
        ((Vec3 *)effect_position)->x =
            descriptor->position->x + delta.x * scale;
        ((Vec3 *)effect_position)->y = state->position_y_03C;
        ((Vec3 *)effect_position)->z =
            descriptor->position->z + delta.z * scale;
        limit = geometry_points_distance(effect_position, &destination);
        climb_mount_path_follow.x = ((Vec3 *)effect_position)->x;
        climb_mount_path_follow.z = state->position_y_03C;
        climb_mount_path_follow.target_x = ((Vec3 *)effect_position)->z;
        climb_mount_path_follow.scale = lbl_80349D68;
        climb_mount_path_follow.kind = 2;
        climb_mount_path_follow.mask = 0x7FFFFFFF;
        climb_mount_path_follow.height = lbl_80349D40;
        climb_mount_path_follow.id = *(u16 *)((u8 *)state->route_1B8 + 0x2A);
        climb_mount_path_follow.mode = 1;
        script_object_queue_path_follow(0xFFFF, 1, &climb_mount_path_follow);
        if (limit >= distance) {
            spawn_position.x = lbl_80349D44;
            spawn_position.y =
                lbl_80349DE0 - lbl_80349D5C *
                (f32)camera_yaw_between_points(player_climb_volume->position,
                                 (Vec3 *)effect_position);
            spawn_position.z = lbl_80349D44;
            script_object_queue_tag0a(0xFFFF, &spawn_position, 5, 2, 0x7FFFFFFF, 200);
        }
        script_task_queue_tag0d(0xFFFF);
        state->state_172 = 1;
        break;
    case 1:
        state->saved_position_104.x = state->position_x_038;
        state->saved_position_104.y = state->position_y_03C;
        state->saved_position_104.z = state->position_z_040;
        ((s32 *)&state->saved_position_104)[3] = state->rotation_x_044;
        ((s32 *)&state->saved_position_104)[4] = state->rotation_y_048;
        ((s32 *)&state->saved_position_104)[5] = state->rotation_z_04C;
        if (player_climb_volume->kind == 0x22) {
            actor_note_selected_change(36, state);
        } else {
            actor_note_selected_change(33, state);
        }
        state->state_172 = 5;
        break;
    case 5:
        if (state->complete_19C == 1) {
            state->state_172 = 0x10;
        }
        break;
    case 0x10:
        state->position_x_038 = state->saved_position_104.x + *(f32 *)(output + 0x0);
        state->position_y_03C = state->saved_position_104.y + *(f32 *)(output + 0x4);
        state->position_z_040 = state->saved_position_104.z + *(f32 *)(output + 0x8);
        state->rotation_x_044 = ((s32 *)&state->saved_position_104)[3] + *(s32 *)(output + 0xC);
        state->rotation_y_048 = ((s32 *)&state->saved_position_104)[4] + *(s32 *)(output + 0x10);
        state->rotation_z_04C = ((s32 *)&state->saved_position_104)[5] + *(s32 *)(output + 0x14);
        if (state->active_198 == 1) {
            actor_note_selected_change(30, state);
            state->frame_step_18C = state->timer_190;
            state->complete_19C = 1;
            if (player_climb_volume->kind == 0x22) {
                state->state_170 = 11;
            } else {
                state->state_170 = 12;
            }
            state->state_172 = 0;
            state->saved_position_104.x = state->position_x_038;
            state->saved_position_104.y = state->position_y_03C;
            state->saved_position_104.z = state->position_z_040;
            ((s32 *)&state->saved_position_104)[3] = state->rotation_x_044;
            ((s32 *)&state->saved_position_104)[4] = state->rotation_y_048;
            ((s32 *)&state->saved_position_104)[5] = state->rotation_z_04C;
            delta.x = player_climb_volume->position->x - state->position_x_038;
            delta.y = lbl_80349D44;
            delta.z = player_climb_volume->position->z - state->position_z_040;
            state->velocity_0B4.z = -vector_normalise(&delta);
            state->velocity_0B4.x = lbl_80349D44;
            state->velocity_0B4.y = lbl_80349D44;
            state->rotation_0C0 = 0;
            state->rotation_0C4 = 0;
            state->rotation_0C8 = 0;
            state->state_16C = 1;
            state->position_x_038 = player_climb_volume->position->x;
            state->position_z_040 = player_climb_volume->position->z;
            state->saved_position_104.x = state->position_x_038;
            state->saved_position_104.y = state->position_y_03C;
            state->saved_position_104.z = state->position_z_040;
            ((s32 *)&state->saved_position_104)[3] = state->rotation_x_044;
            ((s32 *)&state->saved_position_104)[4] = state->rotation_y_048;
            ((s32 *)&state->saved_position_104)[5] = state->rotation_z_04C;
        }
        break;
    }
}
