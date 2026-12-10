extern int inventory_item_value_by_kind(int arg0, int arg1);

/* Status column value for id: attribute key 4 via inventory_item_value_by_kind, 0 for id -1. */
int status_column_value_kind4(short arg0) {
    if (arg0 == -1) {
        return 0;
    }

    return (short)inventory_item_value_by_kind(arg0, 4);
}
