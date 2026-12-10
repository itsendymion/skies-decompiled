typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define CONTROLLER(route) (*(void **)((char *)(route) + 0x1C8))
#define VALUE_TABLE(controller) \
    (*(u32 **)((char *)(controller) + 0x1C))

extern const f32 lbl_8034BBE0;

static inline u32 LookupValue(void *route, u32 index) {
    void *controller;
    u32 result;
    s32 valid;
    u32 *table;

    result = 0;
    valid = 0;
    if (route != 0) {
        controller = CONTROLLER(route);

        if (controller != 0) {
            table = VALUE_TABLE(controller);

            /* table[0] is the entry count; values start at table[1]. */
            if (table != 0 && table[0] != 0 && table[0] > index) {
                valid = 1;
            }
        }
    }

    if (valid != 0) {
        controller = CONTROLLER(route);
        table = VALUE_TABLE(controller);
        result = table[index + 1];
    }

    return result;
}

/*
 * Resets a route's motion state (previous values saved to +0x1A0 and +0xF0)
 * and selects +0xE8 from the controller's +0x1C count-prefixed table, or 0
 * when the index is out of range.
 */
void actor_record_motion_restart(char *route, u32 index) {
    if (route == 0) {
        return;
    }

    *(f32 *)(route + 0x1A0) = *(f32 *)(route + 0x18C);
    *(f32 *)(route + 0x18C) = lbl_8034BBE0;
    *(f32 *)(route + 0x1A4) = lbl_8034BBE0;
    *(u32 *)(route + 0x198) = 0;
    *(u32 *)(route + 0x19C) = 0;
    *(u32 *)(route + 0xF0) = *(u32 *)(route + 0xE8);
    *(u32 *)(route + 0xE8) = LookupValue(route, index);
}
