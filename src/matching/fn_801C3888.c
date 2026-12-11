typedef float f32;
typedef unsigned char u8;

typedef struct PanelRecordStepSizeRecord {
    char pad_00[0x1C];
    f32 value_1C;
    f32 value_20;
    char pad_24[0x1C];
    u8 flag_40;
    u8 state_41;
} PanelRecordStepSizeRecord;

extern const f32 lbl_8034BBA8;
extern const f32 lbl_8034BBB0;
extern const f32 lbl_8034BBB4;
extern const f32 lbl_8034BBCC;

int panel_record_step_size(PanelRecordStepSizeRecord *record, u8 direction) {
    if (direction == 1) {
        f32 value = record->value_1C;

        if (value >= lbl_8034BBB0) {
            record->value_1C = lbl_8034BBB0;
            record->value_20 = lbl_8034BBB4;
            record->state_41 = 1;
            return 1;
        }

        record->value_1C = value + lbl_8034BBB4;
        record->value_20 += lbl_8034BBCC;
        return 0;
    }

    {
        f32 value = record->value_1C;

        if (value <= lbl_8034BBA8) {
lower_limit:
            record->value_1C = lbl_8034BBA8;
            record->value_20 = lbl_8034BBA8;
            record->state_41 = 0;
            return 1;
        }

        record->value_1C = value - lbl_8034BBB4;
        record->value_20 -= lbl_8034BBCC;
        if (record->value_1C <= lbl_8034BBA8) {
            goto lower_limit;
        }
    }

    return 0;
}
