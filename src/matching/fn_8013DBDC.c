typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipItemPageStepInput {
    u32 currentButtons;
    u32 previousButtons;
    u32 pressedButtons;
    u32 directionFlags;
    u32 releasedButtons;
    u32 analogX;
    u32 analogY;
    u32 triggerLeft;
    u32 triggerRight;
} ShipItemPageStepInput;

extern ShipItemPageStepInput lbl_8030A6D4[];
extern s32 active_pad_index;
extern s32 ship_item_page_wrap(s32 first, s32 second, s32 direction);

/* Step the inventory page with pad direction bits 1/2, wrapped by
   ship_item_page_wrap to the page count of the mode. */
s32 ship_item_page_step(s32 first, s32 value) {
    s32 direction;
    u32 flags;
    ShipItemPageStepInput *inputs;

    inputs = lbl_8030A6D4;
    flags = inputs[active_pad_index].directionFlags;
    direction = 0;
    if ((flags & 1) != 0) {
        direction = -1;
    }
    if ((flags & 2) != 0) {
        direction++;
    }
    /* ship_item_page_wrap reads only its first two arguments */
    return ship_item_page_wrap(first, value + direction, direction);
}
