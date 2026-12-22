typedef int (*Fn80185AFCEnabled)(void);

extern Fn80185AFCEnabled formation_slot_available[5];
extern unsigned char menu_screen_table[];
extern float lbl_8034B224;
extern float lbl_8034B230;

extern void panel_record_reset_to_lower(void *record);
extern void panel_record_set_target(float *record, float first, float second);
extern void panel_record_set_position(float *record, float first, float second);

void formation_screen_reset_rows(void) {
    int i;
    float value;
    void *record;

    for (i = 0; i < 4; i++) {
        if (formation_slot_available[i]() != 0) {
            record = *(unsigned char **)(*(unsigned char **)(menu_screen_table + 0x78 + i * 4) + 0x24) + 8;
            value = (float)(i * 64 + 61);
            panel_record_reset_to_lower(record);
            panel_record_set_target((float *)record, lbl_8034B224, value);
            panel_record_set_position((float *)record, lbl_8034B224, value);
        }
    }

    record = *(unsigned char **)(*(unsigned char **)(menu_screen_table + 0x88) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_set_target((float *)record, lbl_8034B224, lbl_8034B230);
    panel_record_set_position((float *)record, lbl_8034B224, lbl_8034B230);
}
