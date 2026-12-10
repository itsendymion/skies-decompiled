extern int ship_item_count_usable(int index);

int ship_slots_either_positive(void) {
    int result = 0;
    int index;

    for (index = 0; index < 2; index++) {
        if (ship_item_count_usable(index) > 0) {
            result = 1;
            break;
        }
    }

    return result;
}
