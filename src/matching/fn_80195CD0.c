typedef signed char s8;
typedef unsigned char u8;

typedef struct {
    int field_0;
    int field_4;
    u8 field_8;
    s8 field_9;
    unsigned char pad_a[0x86];
} InventoryQueryPageCountEntry;

void inventory_query_equipment(InventoryQueryPageCountEntry *entry);
void inventory_query_items(InventoryQueryPageCountEntry *entry);
void inventory_query_arts(InventoryQueryPageCountEntry *entry);
void inventory_query_special_arts(InventoryQueryPageCountEntry *entry);

/* Runs a menu list query (member, category, builder mode, page) and returns
 * its page count (query byte +0x09); returns 1 when the category is -1.
 */
int inventory_query_page_count(s8 arg0, s8 arg1, int mode, u8 arg3) {
    InventoryQueryPageCountEntry entry;
    int ret = 1;

    entry.field_0 = arg0;
    entry.field_4 = arg1;
    /* +0x08: requested page */
    entry.field_8 = arg3;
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
    inventory_query_arts(&entry);
    goto done;
mode_0:
    inventory_query_items(&entry);
    goto done;
mode_3:
    inventory_query_equipment(&entry);
    goto done;
mode_2:
    inventory_query_special_arts(&entry);
    goto done;
mode_4:
    inventory_query_equipment(&entry);
done:
    /* the builders set category -1 when there is nothing to list */
    if (entry.field_4 != -1) {
        /* page count written by inventory_query_item_rows/fn_801F1590; not set by modes 1/2 */
        ret = entry.field_9;
    }
    return ret;
}
