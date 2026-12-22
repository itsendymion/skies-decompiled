typedef signed int s32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

extern char world_map_warp_to_position_stage_name[];
extern Vec3f world_map_warp_position;
extern s32 lbl_8030A2DC[3];
extern s32 world_map_warp_pending;

extern void warp_request_stage_unparsed(char *name);

void world_map_warp_to_position(float x, float y, float z)
{
    warp_request_stage_unparsed(world_map_warp_to_position_stage_name);
    world_map_warp_position.x = x;
    lbl_8030A2DC[0] = 0;
    world_map_warp_position.y = y;
    world_map_warp_position.z = z;
    lbl_8030A2DC[1] = 0;
    lbl_8030A2DC[2] = 0;
    world_map_warp_pending = 1;
}
