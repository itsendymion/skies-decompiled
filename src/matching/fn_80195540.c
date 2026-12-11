typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    s32 field_0;
    s32 field_4;
    u8 field_8;
} FieldMenuBuildCurrentQueryOut;

typedef struct {
    u8 pad_0[0x14];
    s32 field_14;
    u8 pad_18[0x2C];
    s32 field_44;
} FieldMenuBuildCurrentQueryEntry;

extern u8 menu_page_records[];
extern s8 game_progress[];

extern void inventory_query_equipment(FieldMenuBuildCurrentQueryOut *);
extern void inventory_query_items(FieldMenuBuildCurrentQueryOut *);
extern void inventory_query_arts(FieldMenuBuildCurrentQueryOut *);
extern void inventory_query_special_arts(FieldMenuBuildCurrentQueryOut *);

void *field_menu_build_current_query(FieldMenuBuildCurrentQueryOut *out) {
    s32 index;
    s32 mode;
    s32 table_index;
    s8 call_index;
    FieldMenuBuildCurrentQueryEntry *entry;
    s32 value;

    index = *(s32 *)(menu_page_records + 0x7C);
    mode = *(s32 *)(menu_page_records + 0x16C);
    value = game_progress[index + 0x328];

    switch (mode) {
    case 0:
        table_index = 7;
        call_index = 0;
        break;
    case 1:
        table_index = 5;
        call_index = 1;
        break;
    case 2:
        table_index = 10;
        call_index = 2;
        break;
    case 3:
        table_index = 8;
        call_index = 3;
        break;
    }

    entry = (FieldMenuBuildCurrentQueryEntry *)(menu_page_records + table_index * 0x78);
    {
        s32 field_14 = entry->field_14;
        s32 field_44 = entry->field_44;

        out->field_0 = value;
        out->field_4 = field_14;
        out->field_8 = field_44;
    }

    switch (call_index) {
    case 1:
        inventory_query_arts(out);
        break;
    case 0:
        inventory_query_items(out);
        break;
    case 3:
        inventory_query_equipment(out);
        break;
    case 2:
        inventory_query_special_arts(out);
        break;
    case 4:
        inventory_query_equipment(out);
        break;
    }

    return entry;
}
