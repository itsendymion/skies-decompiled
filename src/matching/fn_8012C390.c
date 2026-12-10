typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

extern u8 *ship_command_wheel;
extern const f32 lbl_8034A430;
extern const f32 lbl_8034A434;

void ship_command_wheel_set_mode(u8 value) {
    s8 *inner = *(s8 **)(ship_command_wheel + 0x24);

    if (inner[0x67] != 1) {
        *(f32 *)(inner + 0x54) = lbl_8034A430;
        *(f32 *)(*(s8 **)(ship_command_wheel + 0x24) + 0x58) = lbl_8034A434;
    }

    (*(u8 **)(ship_command_wheel + 0x24))[0x67] = value;
    (*(u8 **)(ship_command_wheel + 0x24))[0x68] = 0;
}
