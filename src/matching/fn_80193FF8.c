extern int inventory_sort_order;
extern void inventory_sort_category(int arg0, int arg1);

/*
 * Toggles the sort-direction word and sorts inventory category arg0
 * with it (inventory_sort_category comparator flag). Called by inventory_sort_apply_choice.
 */
void inventory_sort_flip_order(int arg0) {
    /* inventory_sort_order starts at 1 in the DOL image, so the first sort uses flag 0. */
    int state = inventory_sort_order == 0;

    inventory_sort_order = state;
    inventory_sort_category(arg0, state);
}
