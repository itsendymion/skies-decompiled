typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipListCursorStepInput {
    u32 currentButtons;
    u32 previousButtons;
    u32 pressedButtons;
    u32 directionFlags;
    u32 releasedButtons;
    u32 analogX;
    u32 analogY;
    u32 triggerLeft;
    u32 triggerRight;
} ShipListCursorStepInput;

extern ShipListCursorStepInput lbl_8030A6D4[];
extern s32 active_pad_index;
extern s32 ship_command_list_clamp_cursor(s32 first, s32 second);

/*
 * List cursor step from the active pad's d-pad word (+0x0C): up -1 /
 * down +1, falling back to left -1 / right +1; clamped by ship_command_list_clamp_cursor.
 */
s32 ship_list_cursor_step(s32 value) {
    ShipListCursorStepInput *inputs;
    s32 direction;
    u32 flags;

    inputs = lbl_8030A6D4;
    direction = 0;
    flags = inputs[active_pad_index].directionFlags;
    /* up */
    if ((flags & 8) != 0) {
        direction = -1;
    }
    /* down */
    if ((flags & 4) != 0) {
        direction++;
    }
    if (direction == 0) {
        direction = 0;
        /* left */
        if ((flags & 1) != 0) {
            direction = -1;
        }
        /* right */
        if ((flags & 2) != 0) {
            direction++;
        }
    }
    return ship_command_list_clamp_cursor(value + direction, direction);
}
