extern void ship_camera_push_pose_history(void* destination, void* source, void* context);

/*
 * Forwards (input pose, output, direction) to the pose-history driver ship_camera_push_pose_history.
 */
void ship_camera_forward_pose_history(void* destination, void* source, void* context) {
    ship_camera_push_pose_history(destination, source, context);
}
