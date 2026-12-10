typedef unsigned char u8;
typedef signed char s8;

extern u8 *ship_command_wheel;

int ship_command_wheel_is_in_mode(void) {
    return (s8)(*(u8 **)(ship_command_wheel + 0x24))[1] != 0;
}
