typedef unsigned char u8;

typedef struct PartyStatusResetRowsGlobal {
    u8 pad_00[0x10];
    u8 *entries[0x100];
} PartyStatusResetRowsGlobal;

extern PartyStatusResetRowsGlobal menu_screen_table;

extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);

extern const float lbl_8034B1FC;
extern const float lbl_8034B204;
extern const float lbl_8034B210;
extern const float lbl_8034B214;

extern u8 *field_menu_root;
extern const float lbl_8034B218, lbl_8034B21C;
extern void panel_record_start_two_axis(void *, int, int, float, float);
extern void panel_record_set_animation_state(void *, int, unsigned short);
void party_status_animate_rows(void) {
    u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    int i;
    float *record;
    for (i = 0; i < *(signed char *)((u8 *)&menu_screen_table + 0x0C); i++) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[i] + 0x24) + 8);
        if (i == *(int *)(state + 4)) {
            panel_record_start_two_axis(record, 6, 4, lbl_8034B218, lbl_8034B21C);
            panel_record_set_animation_state(record, 15, (unsigned short)i);
        } else {
            panel_record_start_two_axis(record, 6, 5, lbl_8034B210, (float)(i * 64 + 61));
            panel_record_set_animation_state(record, 15, (unsigned short)i);
        }
    }
    if (field_menu_ship_target_available() != 0) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[4] + 0x24) + 8);
        if (*(int *)(state + 4) == 4) {
            panel_record_start_two_axis(record, 6, 4, lbl_8034B218, lbl_8034B21C);
            panel_record_set_animation_state(record, 15, 4);
        } else {
            panel_record_start_two_axis(record, 6, 5, lbl_8034B210, lbl_8034B204);
            panel_record_set_animation_state(record, 15, 4);
        }
        record =
            (float *)(*(u8 **)(menu_screen_table.entries[0x6C + *(int *)(state + 0x14)] + 0x24) + 8);
        panel_record_start_two_axis(record, 6, 5, lbl_8034B1FC, lbl_8034B204);
        panel_record_set_animation_state(record, 15, 4);
    }
    for (i = 0; i < *(signed char *)((u8 *)&menu_screen_table + 0x0C); i++) {
        record =
            (float *)(*(u8 **)(menu_screen_table.entries[6 + i * 5 + *(int *)(state + 0x44)] + 0x24) +
                      8);
        panel_record_start_two_axis(record, 6, -1, lbl_8034B1FC, (float)(i * 64 + 61));
        panel_record_set_animation_state(record, 15, (unsigned short)i);
    }
    if (party_status_always_true() == 1) {
        record = (float *)(*(u8 **)(menu_screen_table.entries[5] + 0x24) + 8);
        panel_record_start_two_axis(record, 6, 5, lbl_8034B210, lbl_8034B214);
        panel_record_set_animation_state(record, 15, 6);
    }
}
