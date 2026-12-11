typedef float f32;
typedef unsigned char u8;

typedef struct PanelRecordResetToLowerRecord {
    char pad0[0x1c];
    f32 field_1c;
    f32 field_20;
    char pad24[0x10];
    f32 field_34;
    char pad38[0x8];
    u8 field_40;
    u8 field_41;
} PanelRecordResetToLowerRecord;

extern f32 lbl_8034BBA8;
extern f32 lbl_8034BBAC;

/*
 * Resets an animated record to its lower endpoint (0, 0, +0x41 = 0); counterpart
 * of panel_record_reset_to_upper (12, 4, +0x41 = 1).
 */
void panel_record_reset_to_lower(PanelRecordResetToLowerRecord *record) {
    /* lbl_8034BBA8 = 0.0f. */
    f32 value = lbl_8034BBA8;

    record->field_1c = value;
    record->field_20 = value;
    record->field_41 = 0;
    if (record->field_40 != 0) {
        /* lbl_8034BBAC = 0.7f (panel_record_reset_to_upper uses 1.0f here). */
        record->field_34 = lbl_8034BBAC;
    }
}
