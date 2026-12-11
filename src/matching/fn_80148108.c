typedef struct {
    char pad_0[0x8];
    int value;
} ShipSceneControllerClearFlagChild;

typedef struct {
    char pad_0[0x24];
    ShipSceneControllerClearFlagChild *child;
} ShipSceneControllerClearFlagState;

extern ShipSceneControllerClearFlagState *ship_scene_camera;

/* Script command (script_op_ship_scene_controller_clear_flag): clears the scene controller's +8 flag. */
void ship_scene_controller_clear_flag(void) {
    ShipSceneControllerClearFlagState *state = ship_scene_camera;

    if (state != 0) {
        state->child->value = 0;
    }
}
