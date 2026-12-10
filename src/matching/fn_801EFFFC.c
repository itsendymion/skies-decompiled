typedef signed short s16;

extern void inventory_add_to_list(s16 value, int mode);

void inventory_add_category0(s16 value) {
    inventory_add_to_list(value, 0);
}
