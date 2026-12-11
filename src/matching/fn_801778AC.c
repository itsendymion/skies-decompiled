typedef struct InventorySortApplyChoiceRecord {
    unsigned char pad_00[0x14];
    int state_14;
} InventorySortApplyChoiceRecord;

typedef struct InventorySortApplyChoiceOwner {
    unsigned char pad_00[0x24];
    InventorySortApplyChoiceRecord **records_24;
} InventorySortApplyChoiceOwner;

extern InventorySortApplyChoiceOwner *field_menu_root;

extern void inventory_sort_flip_order(int arg0);
extern void inventory_sort_with_toggle(int arg0, int arg1);

void inventory_sort_apply_choice(void)
{
    int state;

    state = field_menu_root->records_24[0]->state_14;
    switch (state) {
    case 0:
        inventory_sort_flip_order(3);
        break;
    case 1:
        inventory_sort_flip_order(0);
        break;
    case 2:
        inventory_sort_flip_order(1);
        break;
    case 3:
        inventory_sort_flip_order(2);
        break;
    case 4:
        inventory_sort_with_toggle(5, 1);
        inventory_sort_with_toggle(6, 0);
        inventory_sort_with_toggle(7, 0);
        break;
    case 5:
        inventory_sort_flip_order(4);
        break;
    }
}
