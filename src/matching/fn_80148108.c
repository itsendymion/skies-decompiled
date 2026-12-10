typedef struct {
    char pad_0[0x8];
    int value;
} Fn80148108Child;

typedef struct {
    char pad_0[0x24];
    Fn80148108Child *child;
} Fn80148108State;

extern Fn80148108State *ship_scene_camera;

/* Script command (script_op_ship_scene_controller_clear_flag): clears the scene controller's +8 flag. */
void ship_scene_controller_clear_flag(void) {
    Fn80148108State *state = ship_scene_camera;

    if (state != 0) {
        state->child->value = 0;
    }
}
