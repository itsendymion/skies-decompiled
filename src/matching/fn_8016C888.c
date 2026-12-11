typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SailingPanelStepRecord {
    u8 mode_00;
    s8 hidden_01;
    s8 state_02;
    u8 pad_03;
    f32 current_x_04;
    f32 current_y_08;
    u8 pad_0C[0x1C];
    s8 phase_28;
} SailingPanelStepRecord;

typedef struct SailingPanelStepOwner {
    u8 pad_00[0x24];
    SailingPanelStepRecord *record_24;
} SailingPanelStepOwner;

extern SailingPanelStepOwner *sailing_panel_node;
extern const f32 lbl_8034AC38;
extern const f32 lbl_8034AC3C;

extern void interpolation_target_set_six(f32 x, f32 y, f32 *interpolation);
extern s32 interpolation_step_two_axis(f32 *interpolation);
extern void sailing_panel_step_gauge(s32 mode);
extern void sailing_panel_draw(void);

s32 sailing_panel_step(void) {
    SailingPanelStepOwner *owner = sailing_panel_node;
    SailingPanelStepRecord *record = owner->record_24;

    switch (record->state_02) {
    case 10:
        break;
    case 4:
        if (owner != 0) {
            record->hidden_01 = 0;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->current_x_04 = lbl_8034AC38;
            sailing_panel_node->record_24->current_y_08 = lbl_8034AC3C;
        }
        if (sailing_panel_node != 0) {
            interpolation_target_set_six(lbl_8034AC38, lbl_8034AC38, &sailing_panel_node->record_24->current_x_04);
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->state_02 = 6;
        }
        break;
    case 5:
        if (owner != 0) {
            record->hidden_01 = 0;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->current_x_04 = lbl_8034AC38;
            sailing_panel_node->record_24->current_y_08 = lbl_8034AC38;
        }
        if (sailing_panel_node != 0) {
            interpolation_target_set_six(lbl_8034AC38, lbl_8034AC3C, &sailing_panel_node->record_24->current_x_04);
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->state_02 = 6;
        }
        break;
    case 6:
        if (interpolation_step_two_axis(&record->current_x_04) == 1) {
            if (sailing_panel_node != 0) {
                sailing_panel_node->record_24->state_02 = 10;
            }
        }
        break;
    case 7:
        if (owner != 0) {
            record->hidden_01 = 0;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->current_x_04 = lbl_8034AC38;
            sailing_panel_node->record_24->current_y_08 = lbl_8034AC38;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->state_02 = 10;
        }
        break;
    case 8:
        if (owner != 0) {
            record->hidden_01 = 1;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->current_x_04 = lbl_8034AC38;
            sailing_panel_node->record_24->current_y_08 = lbl_8034AC38;
        }
        if (sailing_panel_node != 0) {
            sailing_panel_node->record_24->state_02 = 10;
        }
        break;
    }
    sailing_panel_step_gauge(sailing_panel_node->record_24->phase_28);
    if (sailing_panel_node->record_24->hidden_01 == 0) {
        sailing_panel_draw();
    }
    return 1;
}
