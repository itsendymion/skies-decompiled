typedef signed short s16;

extern void inventory_take_from_list(s16 value, int mode);

void inventory_take_category1(s16 value) {
    inventory_take_from_list(value, 1);
}
