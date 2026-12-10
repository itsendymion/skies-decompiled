extern int lbl_803467CC;
extern void inventory_sort_category(int arg0, int arg1);

/*
 * Toggles the sort-direction word and sorts inventory category arg0
 * with it (inventory_sort_category comparator flag). Called by inventory_sort_apply_choice.
 */
void inventory_sort_flip_order(int arg0) {
    /* lbl_803467CC starts at 1 in the DOL image, so the first sort uses flag 0. */
    int state = lbl_803467CC == 0;

    lbl_803467CC = state;
    inventory_sort_category(arg0, state);
}
