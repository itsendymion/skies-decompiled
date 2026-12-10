extern void* active_pad_index;
extern int rumble_channel_available(void* object);

/* Return active_pad_index when rumble_channel_available accepts it, otherwise -1. rumble_channel_available only
 * accepts 0, so the result is 0 or -1 in practice. */
int rumble_default_channel(void) {
    int result = rumble_channel_available(active_pad_index);
    int output = -1;
    if (result != 0) {
        output = (int)active_pad_index;
    }
    return output;
}
