typedef signed short s16;

extern unsigned char lbl_802EE634[];
extern void *item_data_row(s16 id);

void *item_data_row_or_blank(s16 id) {
    if (id != -1) {
        return item_data_row(id);
    }
    return lbl_802EE634;
}
