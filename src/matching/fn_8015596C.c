extern void* ship_auto_camera_table;
extern void ship_camera_state_register(void* state, int value);

/* Script consumer (script_op_ship_auto_camera): registers an auto-camera record through
 * ship_camera_state_register. `value` is really the block pointer. */
void ship_script_register_auto_camera(int value) {
    ship_camera_state_register(ship_auto_camera_table, value);
}
