extern unsigned char *ship_command_wheel;

/* Sets the wheel's signed rotation step (inner +6), used by the mode-3/4
 * rotation in ship_command_wheel_resource_step. */
void ship_command_wheel_set_rotation_step(int arg0) {
    if (ship_command_wheel == 0) {
        return;
    }
    (*(unsigned char **)(ship_command_wheel + 0x24))[6] = arg0;
}
