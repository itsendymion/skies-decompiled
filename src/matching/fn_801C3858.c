typedef float f32;
typedef unsigned char u8;

typedef struct PanelRecordResetToUpperRecord {
    char pad0[0x1c];
    f32 field_1c;
    f32 field_20;
    char pad24[0x10];
    f32 field_34;
    char pad38[0x8];
    u8 field_40;
    u8 field_41;
} PanelRecordResetToUpperRecord;

extern const f32 lbl_8034BBB0;
extern const f32 lbl_8034BBB4;
extern const f32 lbl_8034BBB8;

void panel_record_reset_to_upper(PanelRecordResetToUpperRecord *record) {
    record->field_1c = lbl_8034BBB0;
    record->field_20 = lbl_8034BBB4;
    record->field_41 = 1;
    if (record->field_40 != 0) {
        record->field_34 = lbl_8034BBB8;
    }
}
