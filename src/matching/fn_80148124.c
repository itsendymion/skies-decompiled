typedef struct {
    char pad_0[0x8];
    int value;
} ShipSceneControllerSetFlagAndRequestChild;

typedef struct {
    char pad_0[0x24];
    ShipSceneControllerSetFlagAndRequestChild *child;
} ShipSceneControllerSetFlagAndRequestState;

extern ShipSceneControllerSetFlagAndRequestState *ship_scene_camera;

extern void camera_view_request_start(int);

/*
 * Script command (script_op_ship_scene_controller_set_flag): sets the scene controller's +8 flag and
 * starts request kind 0.
 */
void ship_scene_controller_set_flag_and_request(void) {
    ShipSceneControllerSetFlagAndRequestState *state = ship_scene_camera;

    if (state != 0) {
        state->child->value = 1;
    }

    camera_view_request_start(0);
}
