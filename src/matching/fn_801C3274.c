typedef float f32;
typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ResourcePair {
    s8 first;
    u8 second;
} ResourcePair;

typedef struct PanelRecordStepRecord {
    u8 pad_00[0x04];
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    u8 pad_1c[0x24];
    u8 field_40;
    u8 field_41;
    u16 field_42;
    u16 field_44;
    u16 field_46;
    s16 field_48;
} PanelRecordStepRecord;

extern ResourcePair panel_slide_sounds[];
extern const f32 lbl_8034BBA8;
extern int panel_record_step_size_and_brightness(PanelRecordStepRecord *record, u8 direction);
extern int panel_record_step_size(PanelRecordStepRecord *record, u8 direction);
extern void sound_effect_play(int first, int enabled, int second);

void panel_record_step(PanelRecordStepRecord *record) {
    int complete;

    if (record == 0) {
        return;
    }

    if (record->field_44 != 0) {
        record->field_44 -= 1;
        return;
    }

    switch (record->field_46) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        if (panel_record_step_size_and_brightness(record, 1) != 0) {
            record->field_46 += 1;
        }
        break;
    case 6:
        if (record->field_48 < 27 && record->field_48 != -1) {
            sound_effect_play(panel_slide_sounds[record->field_48].first, 1,
                        (s8)panel_slide_sounds[record->field_48].second);
        }
        record->field_46 += 1;
        /* fall through */
    case 7:
        if (record->field_42 == 0) {
            complete = 1;
            record->field_04 = record->field_0c;
            record->field_08 = record->field_10;
            record->field_18 = lbl_8034BBA8;
            record->field_14 = lbl_8034BBA8;
        } else {
            complete = 0;
            record->field_04 += record->field_14;
            record->field_08 += record->field_18;
            record->field_42 -= 1;
        }
        if (complete != 0) {
            record->field_46 += 1;
        }
        break;
    case 8:
        if (panel_record_step_size_and_brightness(record, 0) != 0) {
            record->field_46 = 0;
        }
        break;
    case 9:
        break;
    case 10:
        if (panel_record_step_size_and_brightness(record, 0) != 0) {
            record->field_46 += 1;
        }
        break;
    case 11:
        if (record->field_48 < 27 && record->field_48 != -1) {
            sound_effect_play(panel_slide_sounds[record->field_48].first, 1,
                        (s8)panel_slide_sounds[record->field_48].second);
        }
        record->field_46 += 1;
        /* fall through */
    case 12:
        if (record->field_42 == 0) {
            complete = 1;
            record->field_04 = record->field_0c;
            record->field_08 = record->field_10;
            record->field_18 = lbl_8034BBA8;
            record->field_14 = lbl_8034BBA8;
        } else {
            complete = 0;
            record->field_04 += record->field_14;
            record->field_08 += record->field_18;
            record->field_42 -= 1;
        }
        if (complete != 0) {
            record->field_46 += 1;
        }
        break;
    case 13:
        if (panel_record_step_size_and_brightness(record, 1) != 0) {
            record->field_46 = 0;
        }
        break;
    case 14:
        break;
    case 15:
        if (record->field_48 < 27 && record->field_48 != -1) {
            sound_effect_play(panel_slide_sounds[record->field_48].first, 1,
                        (s8)panel_slide_sounds[record->field_48].second);
        }
        record->field_46 += 1;
        /* fall through */
    case 16:
        if (record->field_42 == 0) {
            complete = 1;
            record->field_04 = record->field_0c;
            record->field_08 = record->field_10;
            record->field_18 = lbl_8034BBA8;
            record->field_14 = lbl_8034BBA8;
        } else {
            complete = 0;
            record->field_04 += record->field_14;
            record->field_08 += record->field_18;
            record->field_42 -= 1;
        }
        if (complete != 0) {
            record->field_46 = 0;
        }
        break;
    case 17:
    case 18:
    case 19:
        break;
    case 20:
        if (panel_record_step_size_and_brightness(record, 0) != 0) {
            record->field_46 = 0;
        }
        break;
    case 21:
        if (panel_record_step_size_and_brightness(record, 1) != 0) {
            record->field_46 = 0;
        }
        break;
    case 22:
    case 23:
        break;
    case 24:
        if (panel_record_step_size(record, 0) != 0) {
            record->field_46 = 0;
        }
        break;
    case 25:
        if (panel_record_step_size(record, 1) != 0) {
            record->field_46 = 0;
        }
        break;
    case 26:
        if (panel_record_step_size(record, 0) != 0) {
            record->field_46 = 15;
        }
        break;
    }
}
