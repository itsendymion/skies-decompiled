typedef signed int s32;

typedef struct RumbleChannelAvailableState {
    s32 available;
    unsigned char pad4[0x18];
} RumbleChannelAvailableState;

extern RumbleChannelAvailableState rumble_state;

/* Returns the rumble-available word for pad channel 0, and 0 for any other
   channel. */
s32 rumble_channel_available(s32 channel) {
    return channel == 0 ? rumble_state.available : 0;
}
