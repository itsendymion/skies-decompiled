typedef signed char s8;
typedef unsigned char u8;

typedef struct {
    int field_0;
    int field_4;
    u8 field_8;
} InventoryQueryRunEntry;

void inventory_query_equipment(InventoryQueryRunEntry *entry);
void inventory_query_items(InventoryQueryRunEntry *entry);
void inventory_query_arts(InventoryQueryRunEntry *entry);
void inventory_query_special_arts(InventoryQueryRunEntry *entry);

void inventory_query_run(InventoryQueryRunEntry *entry, s8 arg1, int arg2, int arg3, int mode) {
    entry->field_0 = arg1;
    entry->field_4 = arg2;
    entry->field_8 = (u8)arg3;
    mode = (s8)mode;

    if (mode == 2) {
        goto mode_2;
    }
    if (mode >= 2) {
        goto mode_ge_2;
    }
    if (mode == 0) {
        goto mode_0;
    }
    if (mode >= 0) {
        goto mode_1;
    }
    goto done;

mode_ge_2:
    if (mode == 4) {
        goto mode_4;
    }
    if (mode >= 4) {
        goto done;
    }
    goto mode_3;

mode_1:
    inventory_query_arts(entry);
    goto done;
mode_0:
    inventory_query_items(entry);
    goto done;
mode_3:
    inventory_query_equipment(entry);
    goto done;
mode_2:
    inventory_query_special_arts(entry);
    goto done;
mode_4:
    inventory_query_equipment(entry);
done:;
}
