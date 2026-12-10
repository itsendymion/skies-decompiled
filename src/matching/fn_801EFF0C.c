typedef signed short s16;

extern int item_category(s16 value);
extern void inventory_add_to_list(s16 value, int mode);

void inventory_add_item(s16 value) {
    int mode = item_category(value);

    inventory_add_to_list(value, mode);
}
