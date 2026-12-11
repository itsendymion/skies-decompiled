typedef unsigned char u8;

typedef struct PartyStatusResetRowsGlobal {
    u8 pad_00[0x10];
    u8 *entries[0x100];
} PartyStatusResetRowsGlobal;

extern PartyStatusResetRowsGlobal menu_screen_table;

extern void panel_record_reset_to_lower(void *record);
extern void panel_record_reset_to_upper(void *record);
extern void panel_record_set_target(float *record, float first, float second);
extern void panel_record_set_position(float *record, float first, float second);
extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);

extern const float lbl_8034B1FC;
extern const double lbl_8034B208;
extern const float lbl_8034B204;
extern const float lbl_8034B210;
extern const float lbl_8034B214;

void party_status_reset_rows(void)
{
    int i;
    int j;
    float *record;
    float value;

    for (i = 0; i < *(signed char *)((u8 *)&menu_screen_table + 0x0C); i++) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[i] + 0x24) + 8);
        value = (float)(i * 0x40 + 0x3D);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B210, value);
        panel_record_set_position(record, lbl_8034B210, value);
    }

    if (field_menu_ship_target_available() != 0) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[4] + 0x24) + 8);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B210, lbl_8034B204);
        panel_record_set_position(record, lbl_8034B210, lbl_8034B204);

        record = (float *)(*(u8 **)(menu_screen_table.entries[0x6C] + 0x24) + 8);
        panel_record_reset_to_upper(record);
        panel_record_set_target(record, lbl_8034B1FC, lbl_8034B204);
        panel_record_set_position(record, lbl_8034B1FC, lbl_8034B204);

        record = (float *)(*(u8 **)(menu_screen_table.entries[0x6D] + 0x24) + 8);
        panel_record_reset_to_upper(record);
        panel_record_set_target(record, lbl_8034B1FC, lbl_8034B204);
        panel_record_set_position(record, lbl_8034B1FC, lbl_8034B204);
    }

    for (i = 0; i < *(signed char *)((u8 *)&menu_screen_table + 0x0C); i++) {
        for (j = 0; j < 5; j++) {
            record = (float *)(*(u8 **)(menu_screen_table.entries[6 + i * 5 + j] +
                                        0x24) + 8);
            value = (float)(i * 0x40 + 0x3D);
            panel_record_reset_to_upper(record);
            panel_record_set_target(record, lbl_8034B1FC, value);
            panel_record_set_position(record, lbl_8034B1FC, value);
        }
    }

    if (party_status_always_true() == 1) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[5] + 0x24) + 8);
        panel_record_set_target(record, lbl_8034B210, lbl_8034B214);
        panel_record_set_position(record, lbl_8034B210, lbl_8034B214);
    }
}
