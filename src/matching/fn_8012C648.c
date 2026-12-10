extern unsigned char *ship_command_wheel;

/* Sets the wheel's hidden flag (inner +0); ship_command_wheel_resource_step draws the wheel only
 * while it is 0. */
void ship_command_wheel_set_hidden(int arg0) {
    if (ship_command_wheel == 0) {
        return;
    }
    (*(unsigned char **)(ship_command_wheel + 0x24))[0] = arg0;
}
