extern int lbl_803467D0;
extern void inventory_sort_category(int arg0, int arg1);

/*
 * Sorts an item category through inventory_sort_category, first flipping the shared
 * sort-order flag lbl_803467D0 when toggle is non-zero.
 */
void inventory_sort_with_toggle(int arg0, int arg1) {
    if (arg1 != 0) {
        lbl_803467D0 = lbl_803467D0 == 0;
    }

    inventory_sort_category(arg0, lbl_803467D0);
}
