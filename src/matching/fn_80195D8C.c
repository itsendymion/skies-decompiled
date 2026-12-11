typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int field_0;
    int field_4;
    u32 field_8;
    unsigned char pad_c[8];
} InventoryQueryRowCountEntry;

void inventory_query_equipment(InventoryQueryRowCountEntry *entry);
void inventory_query_items(InventoryQueryRowCountEntry *entry);
void inventory_query_arts(InventoryQueryRowCountEntry *entry);
void inventory_query_special_arts(InventoryQueryRowCountEntry *entry);

/* Runs the same menu list query as inventory_query_page_count and returns how many of
 * the six result rows on the page are filled (0 when the category is -1).
 */
int inventory_query_row_count(s8 arg0, s8 arg1, int mode, u8 arg3) {
    /* entries[0] is the query header; entries[1..6] overlay the six
       0x14-byte result rows at +0x10 (field_8 = row +0x0C entry word) */
    InventoryQueryRowCountEntry entries[7];
    int ret = 0;

    entries[0].field_0 = arg0;
    entries[0].field_4 = arg1;
    *(u8 *)&entries[0].field_8 = arg3;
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
    inventory_query_arts(entries);
    goto done;
mode_0:
    inventory_query_items(entries);
    goto done;
mode_3:
    inventory_query_equipment(entries);
    goto done;
mode_2:
    inventory_query_special_arts(entries);
    goto done;
mode_4:
    inventory_query_equipment(entries);
done:
    if (entries[0].field_4 != -1) {
        ret = 0;
        if (entries[1].field_8 != 0) {
            ret = 1;
            if (entries[2].field_8 != 0) {
                ret = 2;
                if (entries[3].field_8 != 0) {
                    ret = 3;
                    if (entries[4].field_8 != 0) {
                        ret = 4;
                        if (entries[5].field_8 != 0) {
                            ret = 5;
                            if (entries[6].field_8 != 0) {
                                ret = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
