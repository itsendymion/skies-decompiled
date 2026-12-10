extern int ship_item_page_count(int arg0);

int ship_item_page_wrap(int arg0, int index) {
    int count = ship_item_page_count(arg0);
    int result = index;

    if (index < 0) {
        result = count - 1;
    }
    if (result > count - 1) {
        result = 0;
    }
    return result;
}
