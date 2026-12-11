typedef signed char s8;

typedef struct {
    unsigned char pad[0x10];
    s8 field_10;
    unsigned char pad_11[3];
} FieldMenuRefreshQueryEntry;

extern unsigned char *field_menu_root;
extern void field_menu_build_current_query(void *);

/*
 * Rebuilds the query record (field_menu_build_current_query) and returns the signed status byte
 * +0x10 of the currently selected 0x14-byte entry.
 */
int field_menu_refresh_query(FieldMenuRefreshQueryEntry *arg0) {
    unsigned char *child = *(unsigned char **)(field_menu_root + 0x24);
    int *entry = *(int **)child;

    field_menu_build_current_query(arg0);

    /* entry[1] (the selected index) is read after the query rebuild. */
    return arg0[entry[1]].field_10;
}
