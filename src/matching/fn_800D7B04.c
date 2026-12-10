typedef signed char s8;
typedef unsigned char u8;

typedef struct SharedState {
    u8 pad_00[0x11];
    s8 mode_11;
} SharedState;

extern SharedState script_byte_variables;

int field_mode11_not_two(void) {
    return script_byte_variables.mode_11 != 2;
}
