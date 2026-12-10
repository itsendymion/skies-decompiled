typedef signed int s32;
typedef unsigned int u32;

extern char event_flag_bits[];
extern s32 active_pad_index;

extern s32 rumble_channel_available(s32 value);

/* Returns the active controller index when flag 0x10 is set and
   rumble_channel_available reports 1 (only index 0 qualifies), else -1. */
s32 rumble_active_controller(void) {
    s32 result = -1;

    if ((*(u32 *)(event_flag_bits + 0x88) & 0x10) != 0) {
        if (rumble_channel_available(active_pad_index) == 1) {
            result = active_pad_index;
        }
    }

    return result;
}
