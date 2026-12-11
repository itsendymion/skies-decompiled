typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RumbleApplyPacketState {
    s32 available_00;
    s32 motor_on_04;
    s32 fields_08[4];
    s32 level_18;
} RumbleApplyPacketState;

extern u8 rumble_state[];

extern u32 OSGetTick(void);
extern void fn_80240BF8(void *channel, s32 command);

/* Starts, changes or stops the pad-0 rumble (rumble_state is the pad-0
   rumble state) from a rumble packet: the magnitude of input[2] is the
   rumble level, clamped to 7; level 0 stops the motor (PADControlMotor via
   fn_80240BF8) and clears the state, any other level starts it. */
s32 rumble_apply_packet(void *channel, s8 *input)
{
    RumbleApplyPacketState *state = (RumbleApplyPacketState *)rumble_state;
    s32 sign;
    s32 value;
    s8 raw;
    s32 magnitude;
    s32 ready;

    if (state->available_00 == 0) {
        return -2;
    }
    raw = input[2];
    value = raw;
    sign = value >> 31;
    magnitude = sign ^ value;
    magnitude -= sign;
    if (magnitude != state->level_18) {
        if (raw == 0) {
            ready = state->motor_on_04 != 0;
        } else {
            ready = 1;
        }
        if (ready) {
            *(s32 *)(rumble_state + 0x0C) = (u8)input[1] & 1;
            *(u32 *)(rumble_state + 0x10) = OSGetTick();
            state->level_18 = magnitude;
            if (magnitude >= 8) {
                state->level_18 = 7;
            }
            if (state->level_18 == 0) {
                fn_80240BF8(channel, 0);
                *(s32 *)(rumble_state + 0x0C) = 0;
                *(s32 *)(rumble_state + 0x04) = 0;
                *(s32 *)(rumble_state + 0x14) = 0;
                *(s32 *)(rumble_state + 0x08) = 0;
                *(u32 *)(rumble_state + 0x10) = 0;
                *(s32 *)(rumble_state + 0x14) = 0;
                state->level_18 = 0;
                *(s32 *)(rumble_state + 0x04) = 0;
            } else {
                fn_80240BF8(channel, 1);
                *(s32 *)(rumble_state + 0x04) = 1;
            }
            return 0;
        }
    }
}
