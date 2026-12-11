typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipItemListModeStepInput {
    u32 currentButtons;
    u32 previousButtons;
    u32 pressedButtons;
    u32 directionFlags;
    u32 releasedButtons;
    u32 analogX;
    u32 analogY;
    u32 triggerLeft;
    u32 triggerRight;
} ShipItemListModeStepInput;

extern ShipItemListModeStepInput lbl_8030A6D4[];
extern s32 active_pad_index;
extern void ship_item_list_mode_find_usable(s32 first, s32 second);

/* Step the inventory list mode (0..1) with pad direction bits 1/2 through
   ship_item_list_mode_find_usable. Retail callers read ship_item_list_mode_find_usable's result from r3 as the
   return value, although this is declared void. */
void ship_item_list_mode_step(s32 value) {
    ShipItemListModeStepInput *inputs;
    s32 direction;
    u32 flags;

    inputs = lbl_8030A6D4;
    direction = 0;
    flags = inputs[active_pad_index].directionFlags;
    /* bit 1: -1; bit 2: +1; both: 0 */
    if ((flags & 1) != 0) {
        direction = -1;
    }
    if ((flags & 2) != 0) {
        direction++;
    }
    ship_item_list_mode_find_usable(value + direction, direction);
}
