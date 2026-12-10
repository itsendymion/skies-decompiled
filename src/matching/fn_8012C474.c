typedef signed char s8;

typedef struct MaskedFloatState {
    char pad0[0x30];
    float values[8];
    char pad50[0xE];
    s8 mask;
} MaskedFloatState;

typedef struct MaskedFloatOwner {
    char pad0[0x24];
    MaskedFloatState *state;
} MaskedFloatOwner;

extern MaskedFloatOwner *ship_command_wheel;
extern const float lbl_8034A430;
extern const float lbl_8034A438;

void ship_command_wheel_set_mask(s8 mask)
{
    s8 index;

    ship_command_wheel->state->mask = mask;
    for (index = 0; index < 8; index++) {
        if (mask & (1 << index)) {
            ship_command_wheel->state->values[index] = lbl_8034A430;
        } else {
            ship_command_wheel->state->values[index] = lbl_8034A438;
        }
    }
}
