extern unsigned char *ship_command_wheel;

/* Sets the wheel's entry-6 enable byte (inner +3); ship_command_wheel_draw draws
 * entry 6 at 1.0 only when it is 1. */
void ship_command_wheel_set_entry6_enable(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_command_wheel + 0x24);
    inner[3] = arg0;
}
