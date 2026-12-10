typedef signed int s32;

extern s32 ship_item_count_usable(s32 arg0);

s32 ship_item_list_mode_find_usable(s32 value, s32 arg1) {
    s32 temp = value;
    s32 direction;
    s32 count;
    s32 i;

    if (temp < 0) {
        temp = 1;
    }
    if (temp > 1) {
        temp = 0;
    }
    value = temp;

    direction = -1;
    if (arg1 > -1) {
        direction = arg1;
    }

    count = 1;
    if (direction < 1) {
        count = direction;
    }

    if (count != 0) {
        i = 0;
        while (i < 2) {
            if (ship_item_count_usable(value) > 0) {
                break;
            }
            temp = value + count;
            if (temp < 0) {
                temp = 1;
            }
            if (temp > 1) {
                temp = 0;
            }
            value = temp;
            i++;
        }
    }

    return value;
}
