extern unsigned char *ship_command_wheel;

/* Requests shutdown of the ship_command_wheel wheel task (state 2). */
void ship_command_wheel_request_shutdown(void) {
    ship_command_wheel[0x19] = 2;
}
