typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteWarpSubState {
    u8 pad_00[0x28];
    unsigned short value_28;
    unsigned short value_2A;
    s16 value_2C;
    s16 value_2E;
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

void saved_pose_apply(u8 *unused)
{
    (void)unused;
    if (player_actor == 0) {
        return;
    }

    if (player_footprint_points == 1) {
        goto alternate;
    }
    if (saved_pose_valid[0] != 1) {
        goto alternate;
    }

    {
        player_actor->coords_38[0] = *(f32 *)((u8 *)saved_pose_coords + 0x00);
        player_actor->coords_38[1] = *(f32 *)((u8 *)saved_pose_coords + 0x04);
        player_actor->coords_38[2] = *(f32 *)((u8 *)saved_pose_coords + 0x08);
        player_actor->values_44[0] = saved_pose_values[0];
        player_actor->values_44[1] = saved_pose_values[1];
        player_actor->values_44[2] = saved_pose_values[2];
        player_actor->sub_1B8->value_2A = saved_pose_floors[0];
        player_actor->sub_1B8->value_28 = (unsigned short)-1;
        player_actor->sub_1B8->value_2E = (s16)-1;
        player_actor->sub_1B8->value_2C = (s16)-1;
    }
    return;

alternate:
    if (saved_pose_valid[1] != 1) {
        return;
    }
    {
        player_actor->coords_38[0] = saved_pose_coords[3];
        player_actor->coords_38[1] = saved_pose_coords[4];
        player_actor->coords_38[2] = saved_pose_coords[5];
        player_actor->values_44[0] = saved_pose_values[3];
        player_actor->values_44[1] = saved_pose_values[4];
        player_actor->values_44[2] = saved_pose_values[5];
        player_actor->sub_1B8->value_2A = saved_pose_floors[1];
        player_actor->sub_1B8->value_28 = (unsigned short)-1;
        player_actor->sub_1B8->value_2E = (s16)-1;
        player_actor->sub_1B8->value_2C = (s16)-1;
    }
}
