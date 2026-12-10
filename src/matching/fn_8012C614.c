extern unsigned char *ship_command_wheel;

/* Sets the wheel mode (inner +1) dispatched by ship_command_wheel_resource_step. Mode 9
 * (restore) is accepted only while the wheel is in mode 8. */
void ship_command_wheel_set_mode_second(int arg0) {
    unsigned char *root = ship_command_wheel;

    if (root == 0) {
        return;
    }
    /* Mode 9 ends the mode-8 highlight cycle. */
    if ((signed char)arg0 == 9) {
        if ((int)(*(unsigned char **)(root + 0x24))[1] != 8) {
            return;
        }
    }
    (*(unsigned char **)(root + 0x24))[1] = arg0;
}
