typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct PanelRecordStartTwoAxisRecord {
    u8 pad0[0x4];
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    u8 pad1c[0x26];
    u16 field_42;
    u8 pad44[0x4];
    u16 field_48;
} PanelRecordStartTwoAxisRecord;

/*
 * Starts a two-axis interpolation: stores the target id and targets and the
 * per-frame steps (target - current) / duration, then the duration at +0x42.
 * One-axis forms: panel_record_start_if_target_changed, panel_record_start_transition, panel_record_start_y_move.
 */
void panel_record_start_two_axis(PanelRecordStartTwoAxisRecord *record, u16 duration, u16 field_48, f32 field_0c, f32 field_10) {
    u16 duration_u16 = duration;

    record->field_48 = field_48;
    record->field_0c = field_0c;
    record->field_10 = field_10;
    /* No guard: a zero duration gives infinite/NaN steps. */
    record->field_14 = (record->field_0c - record->field_04) / duration_u16;
    record->field_18 = (record->field_10 - record->field_08) / duration_u16;
    record->field_42 = duration;
}
