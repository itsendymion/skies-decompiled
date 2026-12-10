typedef unsigned int u32;
typedef signed int s32;

extern u32 button_action_masks_default[];
extern u32 button_action_masks[];
extern s32 active_pad_index;
extern s32 stick_direction_previous;
extern s32 pad_swap_start_z;
extern s32 active_pad_choice_locked;

void controller_reset_module(void) {
    u32 *source;
    u32 *destination;
    s32 count;

    active_pad_index = 0;
    active_pad_choice_locked = 1;
    source = button_action_masks_default;
    destination = button_action_masks;
    stick_direction_previous = 0;
    count = 5;
    while (--count >= 0) {
        destination[count] = source[count];
    }
    pad_swap_start_z = 0;
}
