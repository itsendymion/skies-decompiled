extern int inventory_sort_toggle;
extern void inventory_sort_category(int arg0, int arg1);

/*
 * Sorts an item category through inventory_sort_category, first flipping the shared
 * sort-order flag inventory_sort_toggle when toggle is non-zero.
 */
void inventory_sort_with_toggle(int arg0, int arg1) {
    if (arg1 != 0) {
        inventory_sort_toggle = inventory_sort_toggle == 0;
    }

    inventory_sort_category(arg0, inventory_sort_toggle);
}
