typedef struct CameraTrackedActorPoseVec3f {
    float x;
    float y;
    float z;
} CameraTrackedActorPoseVec3f;

extern void *player_actor;
extern void camera_actor_pose(void *state, CameraTrackedActorPoseVec3f *position,
                        CameraTrackedActorPoseVec3f *rotation);

void camera_tracked_actor_pose(CameraTrackedActorPoseVec3f *position, CameraTrackedActorPoseVec3f *rotation) {
    void *state = player_actor;

    if (state != 0) {
        camera_actor_pose(state, position, rotation);
    }
}
