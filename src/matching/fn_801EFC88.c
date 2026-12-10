typedef signed short s16;

extern int item_category(s16 value);
extern void inventory_take_from_list(s16 value, int mode);

void inventory_take_item(s16 value) {
    int mode = item_category(value);

    inventory_take_from_list(value, mode);
}
