typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s8 field_0;
    s8 field_1;
    unsigned char pad_2[2];
    s32 field_4;
    s32 field_8;
    u32 flags;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
} FieldMenuFillStatRowEntry;

extern FieldMenuFillStatRowEntry item_stat_rows[];

extern s8 item_category(s16 arg0);
extern s32 item_data_row(s16 arg0);
extern s32 equipment_check_usable(s32 arg0, s16 arg1);
extern s32 inventory_item_value_by_kind(s16 arg0, s32 arg1);

void field_menu_fill_stat_row(s8 arg0, s32 arg1, s8 arg2) {
    u32 *flags;
    FieldMenuFillStatRowEntry *entry = &item_stat_rows[arg0];
    s32 i;
    s32 bit = 1;

    entry->field_0 = arg2;
    item_stat_rows[arg0].field_1 = item_category((s16)arg1);
    item_stat_rows[arg0].field_4 = arg1;
    item_stat_rows[arg0].field_8 = item_data_row((s16)arg1);
    item_stat_rows[arg0].flags = 0;
    flags = &entry->flags;

    for (i = 0; i < 6; i++) {
        if (equipment_check_usable(i, (s16)arg1) != 0) {
            *flags |= bit << i;
        }
    }

    item_stat_rows[arg0].field_10 = (s16)inventory_item_value_by_kind((s16)arg1, 0x10);
    item_stat_rows[arg0].field_14 = (s16)inventory_item_value_by_kind((s16)arg1, 0x11);
    item_stat_rows[arg0].field_18 = (s16)inventory_item_value_by_kind((s16)arg1, 0x01);
    item_stat_rows[arg0].field_1C = (s16)inventory_item_value_by_kind((s16)arg1, 0x12);
    item_stat_rows[arg0].field_20 = (s16)inventory_item_value_by_kind((s16)arg1, 0x13);
    item_stat_rows[arg0].field_24 = (s16)inventory_item_value_by_kind((s16)arg1, 0x14);
    item_stat_rows[arg0].field_28 = (s16)inventory_item_value_by_kind((s16)arg1, 0x04);
}
