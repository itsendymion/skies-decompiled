typedef signed int s32;
typedef unsigned int u32;

#define CONTROLLER(route) (*(void **)((char *)(route) + 0x1C8))
#define VALUE_TABLE(controller) \
    (*(u32 **)((char *)(controller) + 0x1C))

u32 actor_record_motion_entry(void *route, u32 index) {
    void *controller;
    s32 valid;
    u32 result;
    u32 *table;

    result = 0;
    valid = 0;
    if (route != 0) {
        controller = CONTROLLER(route);

        if (controller != 0) {
            table = VALUE_TABLE(controller);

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
