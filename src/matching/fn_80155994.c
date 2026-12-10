extern void* ship_camera_slots;
extern void ship_camera_slot_dispatch_checked(void* state, int value);

/* Script consumer (script_op_ship_basic_camera): configures a basic-camera slot through
 * ship_camera_slot_dispatch_checked. `value` is really the block pointer. */
void ship_script_configure_basic_camera(int value) {
    ship_camera_slot_dispatch_checked(ship_camera_slots, value);
}
