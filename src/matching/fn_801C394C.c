typedef float f32;
typedef unsigned char u8;

typedef struct PanelRecordStepSizeAndBrightnessRecord {
    char pad_00[0x1C];
    f32 value_1C;
    f32 value_20;
    char pad_24[0x10];
    f32 value_34;
    char pad_38[0x08];
    u8 flag_40;
    u8 state_41;
} PanelRecordStepSizeAndBrightnessRecord;

extern const f32 lbl_8034BBA8;
extern const f32 lbl_8034BBAC;
extern const f32 lbl_8034BBB0;
extern const f32 lbl_8034BBB4;
extern const f32 lbl_8034BBB8;
extern const f32 lbl_8034BBC8;
extern const f32 lbl_8034BBCC;

int panel_record_step_size_and_brightness(PanelRecordStepSizeAndBrightnessRecord *record, u8 direction) {
    if (direction == 1) {
        f32 value = record->value_1C;

        if (value >= lbl_8034BBB0) {
            record->value_1C = lbl_8034BBB0;
            record->value_20 = lbl_8034BBB4;
            record->state_41 = 1;
            if (record->flag_40 != 0) {
                record->value_34 = lbl_8034BBB8;
            }
            return 1;
        }

        record->value_1C = value + lbl_8034BBB4;
        record->value_20 += lbl_8034BBCC;
        if (record->flag_40 != 0) {
            record->value_34 = record->value_34 + lbl_8034BBC8;
            if (record->value_34 >= lbl_8034BBB8) {
                record->value_34 = lbl_8034BBB8;
            }
        }
        return 0;
    }

    {
        f32 value = record->value_1C;

        if (value <= lbl_8034BBA8) {
lower_limit:
            record->value_1C = lbl_8034BBA8;
            record->value_20 = lbl_8034BBA8;
            record->state_41 = 0;
            if (record->flag_40 != 0) {
                record->value_34 = lbl_8034BBAC;
            }
            return 1;
        }

        record->value_1C = value - lbl_8034BBB4;
        record->value_20 -= lbl_8034BBCC;
        if (record->flag_40 != 0) {
            record->value_34 -= lbl_8034BBC8;
        }
        if (record->value_1C <= lbl_8034BBA8) {
            goto lower_limit;
        }
    }

    return 0;
}
