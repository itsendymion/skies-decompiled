extern unsigned char *ship_command_wheel;

/* Returns the wheel's entry-6 variant byte (inner +4 of ship_command_wheel);
 * 0 selects resource 0x8C, non-zero 0x8D. */
int ship_command_wheel_get_entry6_variant(void) {
    unsigned char *inner = *(unsigned char **)(ship_command_wheel + 0x24);
    return (signed char)inner[4];
}
