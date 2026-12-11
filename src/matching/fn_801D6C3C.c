typedef signed int s32;

typedef struct RumbleStopAndClearState {
    s32 available_00;
    s32 motor_on_04;
    s32 fields_08[5];
} RumbleStopAndClearState;

extern RumbleStopAndClearState rumble_state;
extern void fn_80240BF8(void *channel, s32 command);

/* Stops the pad-0 rumble motor if it is running and clears the rumble
   state (rumble_state); returns -2 when rumble is unavailable. */
s32 rumble_stop_and_clear(void *channel)
{
    if (rumble_state.available_00 == 0) {
        return -2;
    }

    if (rumble_state.motor_on_04 != 0) {
        fn_80240BF8(channel, 0);
        rumble_state.motor_on_04 = 0;
        rumble_state.fields_08[3] = 0;
        rumble_state.fields_08[0] = 0;
        rumble_state.fields_08[1] = 0;
        rumble_state.fields_08[2] = 0;
        rumble_state.fields_08[3] = 0;
        rumble_state.fields_08[4] = 0;
    }

    return 0;
}
