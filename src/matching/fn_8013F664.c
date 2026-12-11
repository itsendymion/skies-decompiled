typedef signed char s8;
typedef signed int s32;

typedef struct {
    char pad;
    s8 value;
} ShipCommandPageUpdate0Unk;

/*
 * Kind-0 update callback (ship_command_update_handlers[0]): maps the entry's byte 1
 * to a step result: 1 -> 2, 0 -> 1, anything else -> 0.
 */
s32 ship_command_page_update_0(ShipCommandPageUpdate0Unk *arg0) {
    s32 value = arg0->value;
    s32 result = 0;

    /* 1 -> 2, 0 -> 1, otherwise 0 */
    if (value != 1) {
        if (value < 1) {
            if (value >= 0) {
                result = 1;
            }
        }
    } else {
        result = 2;
    }

    return result;
}
