typedef signed int s32;
typedef unsigned int u32;

typedef struct RumbleSetDurationState {
    s32 available;
    u32 motorOn;
    u32 pulseAccumulator;
    u32 flag0C;
    u32 startTick;
    u32 durationTicks;
    u32 level;
} RumbleSetDurationState;

/* rumble_state is the pad-0 rumble state; controller_read_pads stops the motor once
   OSGetTick() - startTick reaches durationTicks. */

extern RumbleSetDurationState rumble_state;

/* Sets the rumble duration to (durationSteps + 1) * 250 ms, in timer ticks.
   The channel argument is not read. */
s32 rumble_set_duration(void *channel, s32 durationSteps) {
    u32 timerTicksPerMillisecond;
    u32 durationMilliseconds;

    if (rumble_state.available == 0) {
        return -2;
    }

    timerTicksPerMillisecond = (*(u32 *)0x800000F8 / 4) / 1000;
    durationMilliseconds = (durationSteps + 1) * 250;
    rumble_state.durationTicks =
        durationMilliseconds * timerTicksPerMillisecond;
    return 0;
}
