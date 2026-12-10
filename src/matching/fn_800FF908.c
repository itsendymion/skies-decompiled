typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct RouteWarpSubState {
    u8 pad_00[0x2A];
    u16 value_2A;
} RouteWarpSubState;

typedef struct RouteWarpState {
    u8 pad_00[0x38];
    f32 coords_38[3];
    s32 values_44[3];
    u8 pad_50[0x168];
    RouteWarpSubState *sub_1B8;
} RouteWarpState;

extern RouteWarpState *player_actor;
extern s32 player_footprint_points;
extern s16 saved_pose_floors[2];
extern s32 saved_pose_valid[2];
extern f32 saved_pose_coords[6];
extern s32 saved_pose_values[6];

void warp_save_player_pose(void) {
    RouteWarpState *state = player_actor;

    if (state == 0) {
        return;
    }

    if (player_footprint_points != 1) {
        saved_pose_valid[0] = 1;
        saved_pose_coords[0] = state->coords_38[0];
        saved_pose_coords[1] = state->coords_38[1];
        saved_pose_coords[2] = state->coords_38[2];
        saved_pose_values[0] = state->values_44[0];
        saved_pose_values[1] = state->values_44[1];
        saved_pose_values[2] = state->values_44[2];
        if (state->sub_1B8 != 0) {
            saved_pose_floors[0] = state->sub_1B8->value_2A;
        } else {
            saved_pose_floors[0] = -1;
        }
    } else {
        saved_pose_valid[1] = 1;
        saved_pose_coords[3] = state->coords_38[0];
        saved_pose_coords[4] = state->coords_38[1];
        saved_pose_coords[5] = state->coords_38[2];
        saved_pose_values[3] = state->values_44[0];
        saved_pose_values[4] = state->values_44[1];
        saved_pose_values[5] = state->values_44[2];
        if (state->sub_1B8 != 0) {
            saved_pose_floors[1] = state->sub_1B8->value_2A;
        } else {
            saved_pose_floors[1] = -1;
        }
    }
}
