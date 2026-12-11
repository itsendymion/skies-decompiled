typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct PanelRecordFinishAnimationRecord {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    f32 target_x_0C;
    f32 target_y_10;
    f32 step_x_14;
    f32 step_y_18;
    f32 width_1C;
    f32 height_20;
    u8 pad_24[0x10];
    f32 scale_34;
    u8 pad_38[8];
    u8 enabled_40;
    u8 visible_41;
    u16 counter_42;
    u16 timer_44;
    u16 state_46;
} PanelRecordFinishAnimationRecord;

extern const f32 lbl_8034BBA8;
extern const f32 lbl_8034BBAC;
extern const f32 lbl_8034BBB0;
extern const f32 lbl_8034BBB4;
extern const f32 lbl_8034BBB8;

static inline void fn_801C30E0_hide(PanelRecordFinishAnimationRecord *record)
{
    record->width_1C = lbl_8034BBA8;
    record->height_20 = lbl_8034BBA8;
    record->visible_41 = 0;
    if (record->enabled_40) {
        record->scale_34 = lbl_8034BBAC;
    }
}

static inline void fn_801C30E0_show(PanelRecordFinishAnimationRecord *record)
{
    record->width_1C = lbl_8034BBB0;
    record->height_20 = lbl_8034BBB4;
    record->visible_41 = 1;
    if (record->enabled_40) {
        record->scale_34 = lbl_8034BBB8;
    }
}

static inline void fn_801C30E0_settle(PanelRecordFinishAnimationRecord *record)
{
    record->x_04 = record->target_x_0C;
    record->y_08 = record->target_y_10;
    record->step_y_18 = lbl_8034BBA8;
    record->step_x_14 = lbl_8034BBA8;
    record->counter_42 = 0;
    record->state_46 = 0;
}

void panel_record_finish_animation(PanelRecordFinishAnimationRecord *record)
{
    if (record == 0) {
        return;
    }
    record->timer_44 = 0;
    switch (record->state_46) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        fn_801C30E0_hide(record);
        fn_801C30E0_settle(record);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        fn_801C30E0_show(record);
        fn_801C30E0_settle(record);
        break;
    case 15:
    case 16:
        fn_801C30E0_settle(record);
        break;
    case 20:
        fn_801C30E0_hide(record);
        record->state_46 = 0;
        break;
    case 21:
        fn_801C30E0_show(record);
        record->state_46 = 0;
        break;
    case 22:
        record->state_46 = 0;
        break;
    case 23:
        record->state_46 = 0;
        break;
    case 24:
        record->state_46 = 0;
        break;
    case 25:
        record->state_46 = 0;
        break;
    }
}
