typedef unsigned char u8;
typedef float f32;

typedef struct SailingPanelStepGaugeRecord {
    u8 pad_00[0x20];
    f32 position_20;
    f32 base_24;
    u8 phase_28;
    u8 pad_29[3];
    f32 speed_2C;
    f32 swing_30;
    f32 level_34;
} SailingPanelStepGaugeRecord;

typedef struct SailingPanelStepGaugeOwner {
    u8 pad_00[0x24];
    SailingPanelStepGaugeRecord *record_24;
} SailingPanelStepGaugeOwner;

extern SailingPanelStepGaugeOwner *sailing_panel_node;


int sailing_panel_step_gauge(int mode) {
    SailingPanelStepGaugeOwner *owner = sailing_panel_node;
    SailingPanelStepGaugeRecord *record = owner->record_24;
    f32 level;

    switch (mode) {
    case 1:
        record->level_34 = 1.0f;
        record->speed_2C = 0.5f;
        record->position_20 -= 3.0f;
        if (record->position_20 < -5.0f) {
            sailing_panel_node->record_24->phase_28 = 2;
        }
        break;
    case 2:
        record->level_34 = 1.0f;
        record->speed_2C = 0.5f;
        break;
    case 3:
        record->level_34 = 1.0f;
        record->speed_2C = 0.5f;
        record->position_20 += 1.0f;
        if (record->position_20 >= 0.0f) {
            sailing_panel_node->record_24->phase_28 = 0;
        }
        break;
    case 0:
        if (165.0f < record->position_20 && record->position_20 < 194.0f) {
            record->level_34 = 0.69f;
            sailing_panel_node->record_24->phase_28 = 4;
        } else {
            record->level_34 = 0.24f;
        }
        record->speed_2C = 1.0f;
        record = sailing_panel_node->record_24;
        record->position_20 = record->base_24;
        if (record->position_20 > 194.0f) {
            record->position_20 = 194.0f;
        }
        break;
    case 4:
        if (165.0f >= record->position_20) {
            record->level_34 = 0.24f;
            sailing_panel_node->record_24->phase_28 = 0;
        } else {
            level = record->level_34 + (0.46f * record->swing_30) / 10.0f;
            if (level < 0.24f || 0.7f < level) {
                record->swing_30 *= -1.0f;
                level += (0.46f * record->swing_30) / 10.0f;
            }
            record->level_34 = level;
        }
        record->speed_2C = 1.0f;
        record = sailing_panel_node->record_24;
        record->position_20 = record->base_24;
        if (record->position_20 > 194.0f) {
            record->position_20 = 194.0f;
        }
        break;
    }
    return mode;
}
