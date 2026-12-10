extern unsigned char *ship_command_wheel;

/* Sets the wheel's entry-7 enable byte (inner +2); ship_command_wheel_draw draws
 * entry 7 at 1.0 only when it is 1. */
void ship_command_wheel_set_entry7_enable(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_command_wheel + 0x24);
    inner[2] = arg0;
}
