typedef unsigned char u8;

typedef struct Fn801949ACTable {
    u8 pad_00[4];
    u8 *data_04;
    u8 pad_08[0x3C];
    int index_44;
} Fn801949ACTable;

extern u8 menu_page_records[];

void *field_menu_selected_grid_row(void) {
    Fn801949ACTable *table;
    int stride;

    switch (*(int *)(menu_page_records + 0x70C)) {
    case 0:
        table = (Fn801949ACTable *)(menu_page_records + 0x780);
        stride = 6;
        break;
    case 1:
        stride = 8;
        table = (Fn801949ACTable *)(menu_page_records + 0x780);
        break;
    }

    return table->data_04 + table->index_44 * stride;
}
