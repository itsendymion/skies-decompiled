typedef struct Vec3f80095360 {
    float x;
    float y;
    float z;
} Vec3f80095360;

extern void *player_actor;
extern void camera_actor_pose(void *state, Vec3f80095360 *position,
                        Vec3f80095360 *rotation);

void camera_tracked_actor_pose(Vec3f80095360 *position, Vec3f80095360 *rotation) {
    void *state = player_actor;

    if (state != 0) {
        camera_actor_pose(state, position, rotation);
    }
}
